# 19. Threads, atomics и memory consistency

[Назад](18-project.md) · [Курс](../README.md) · [Глоссарий](glossary.md) · [Далее](20-runtime-numerics.md)

**Цель:** распознавать data race и объяснять, что именно синхронизирует threads. Это дополнительный урок по Modern C, главы 20–21; нужен весь основной путь до урока 18.

## Shared storage и отдельное выполнение

Threads одного процесса совместно используют address space и могут иметь pointers на одни objects. У каждого есть собственный execution flow и обычно stack. Ссылаться из worker на local caller можно только пока этот object жив; запуск thread не продлевает lifetime автоматически.

Не переносите предположения о Python runtime или GIL на C. **Data race** возникает при conflicting actions разных threads над одним memory location: хотя бы одна action изменяет его, хотя бы одна является non-atomic и нет нужного happens-before ordering. В C data race ведёт к UB. Это сильнее, чем просто «иногда теряется increment».

**Race condition** — более широкая логическая проблема зависимости от timing: она возможна и в программе без data race. Например, две раздельные atomic операции «проверить остаток» и «списать» ещё не образуют единую transaction.

## Happens-before и синхронизация

Внутри thread reasoning опирается на sequenced-before. Synchronization между threads добавляет связи; вместе они позволяют строить **happens-before**. Wall-clock задержка и `sleep` такой связи сами по себе не создают.

```mermaid
flowchart TD
    A["main: initialize shared state"] --> B["start worker 1"]
    A --> C["start worker 2"]
    B --> D["atomic increments"]
    C --> E["atomic increments"]
    D --> J["main: join обоих workers"]
    E --> J
    J --> R["read final result"]
```

**Mutex** защищает critical section и multi-field invariant, если все accesses соблюдают один протокол locking. Condition variable позволяет ждать predicate; проверяйте predicate в цикле под mutex, поскольку wakeup не гарантирует, что условие всё ещё истинно. Для предотвращения deadlock задавайте consistent lock ordering. **Thread-local storage** отделяет per-thread state, но pointer на него тоже требует соблюдения lifetime.

**Atomics** обеспечивают indivisible операции над atomic object и заданный memory ordering. `atomic_fetch_add` — одна read-modify-write operation; сочетание отдельного atomic load и store не равно atomic increment. Atomic type не обязан быть lock-free: implementation может использовать внутренние locks.

## Memory orders без преждевременного усложнения

Default atomic operations используют **sequential consistency**. Для **release/acquire** можно публиковать данные: записи в producer перед release operation становятся упорядочены относительно чтений consumer после подходящей acquire operation, которая наблюдает публикацию. Одного наличия слов acquire/release недостаточно — нужна корректная связь операций.

**Relaxed** сохраняет atomicity и modification order самого atomic object, но не публикует связанные non-atomic данные. В нашем примере threads только увеличивают один counter; после `join` main читает окончательное значение. Здесь relaxed достаточно. Если counter использовать как flag «buffer готов», нужен другой доказанный synchronization protocol.

## Практика и граница ISO C / POSIX

[19_threads.c](../src/19_threads.c) использует **ISO C atomics** из `<stdatomic.h>` и **POSIX pthreads** для start/join, удобные для macOS/Linux. Это явно platform-specific часть курса. ISO C thread API использует `<threads.h>`, `thrd_create`, `thrd_join`, `mtx_t`, `cnd_t`; доступность зависит от implementation. Контракты и types двух API нельзя смешивать.

```sh
make threads
./build/19_threads
```

Ожидаемый результат: `total=20000`. Код проверяет creation failure и присоединяет только успешно созданные threads. Error codes pthreads возвращаются напрямую; их не следует брать из `errno` по аналогии с `strtol`.

На поддерживаемой платформе дополнительная диагностика доступна через [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html):

```sh
make BUILD=build/tsan CFLAGS='-O1 -g -fsanitize=thread' LDFLAGS='-fsanitize=thread' threads
./build/tsan/19_threads
```

TSan собирайте отдельно от ASan. Его platform/runtime support ограничен; обычный `make check` этот необязательный target не запускает. TSan не доказывает отсутствие всех race conditions и deadlocks.

## Упражнения

1. Объясните, почему `volatile unsigned int total` с обычным `++` не заменяет atomic increment.
2. Добавьте mutex-protected пару `count` и `sum`. Запишите invariant, который должен видеть любой reader.
3. Опишите lifetime borrowed context: когда main имеет право закончить block или освободить allocation?
4. Чем отличается «counter статистики» от «flag публикации данных» с точки зрения memory order?

<details>
<summary>Самопроверка</summary>

Volatile не устраняет data race. Shared fields нужно читать и менять под согласованным lock. Context обязан жить, пока worker может им пользоваться; successful join даёт удобную границу окончания. Relaxed counter обеспечивает корректный подсчёт, но сам по себе не синхронизирует payload за publication flag.

</details>

**Книга:** Modern C, §§19.2, 20.1–20.7, 21.1–21.4. Работающие примеры условной переменной, однократной инициализации и публикации release/acquire — в [уроке 24](24-control-concurrency.md).
