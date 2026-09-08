# 15. Debugger, sanitizers и tests

[Назад](14-undefined-behavior.md) · [Курс](../README.md) · [Далее](16-c23.md)

**Цель:** пройти путь от diagnostic до нарушенного контракта, затем проверить исправление.

## Несколько разных инструментов

Compiler warnings обнаруживают часть проблем при translation. **Static analysis** исследует code paths без обычного исполнения; возможны false positives и пропуски. **Dynamic analysis** наблюдает только выполненные paths. Tests задают проверяемые scenarios, а debugger помогает исследовать state конкретного выполнения.

В C `assert(condition)` проверяет programmer invariant и может завершить процесс через `abort`. При `NDEBUG` expression не выполняется. Не помещайте обязательные действия — allocation, I/O, increments — внутрь assert. User input и ожидаемые resource failures требуют обычной обработки ошибок. `_Static_assert` в C17 / `static_assert` в C23 проверяет compile-time condition.

[15_assertions.c](../src/15_assertions.c) ищет максимум, отдельно отвергает empty input и проверяет результат. Вызов функции выполняется **до assert**, поэтому отключение assertions не меняет саму работу.

## Sanitizers

**AddressSanitizer (ASan)** добавляет instrumentation для обнаружения, в частности, out-of-bounds и use-after-free. **UndefinedBehaviorSanitizer (UBSan)** проверяет выбранные категории UB, например signed overflow и часть нарушений alignment. Это не полная проверка ISO C: отсутствие сообщения не доказывает отсутствие UB, и uninitialized reads/aliasing violations могут оставаться незамеченными. Leak detection зависит от platform и runtime configuration. Список возможностей и flags: [ASan](https://clang.llvm.org/docs/AddressSanitizer.html), [UBSan](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html).

```sh
make check
make check-sanitize
make ub
```

Последняя команда **только собирает** намеренно ошибочные программы. Запускайте по одной:

```sh
./build/ub_bounds
./build/ub_lifetime
./build/ub_overflow
```

| Пример | Нарушение | Что искать |
|---|---|---|
| [out_of_bounds.c](../src/unsafe/out_of_bounds.c) | Чтение element 2 при allocation из двух `int` | ASan `heap-buffer-overflow` |
| [use_after_free.c](../src/unsafe/use_after_free.c) | Alias используется после free owner | ASan `heap-use-after-free` |
| [signed_overflow.c](../src/unsafe/signed_overflow.c) | `INT_MAX + 1` | UBSan `signed integer overflow` |

Nonzero exit status здесь ожидается. Точные addresses и stack trace отличаются между средами. Файлы отмечены как intentional UB и исключены из обычной сборки и `check`. Не интерпретируйте результаты их выполнения как разрешённую semantics C.

```mermaid
flowchart LR
    A["sanitizer report"] --> B["первая ошибочная операция"]
    B --> C["allocation / free / index / type"]
    C --> D["исправление контракта"]
    D --> E["regression scenario + повторный запуск"]
```

## Debugger: посмотреть stack frame

На macOS обычно доступен LLDB. После `make build/07_lifetime` начните `lldb ./build/07_lifetime`, затем в debugger выполните:

```text
breakpoint set --name visit
run
frame variable
thread backtrace
next
continue
quit
```

На Linux аналогичный путь в GDB: `gdb ./build/07_lifetime`, затем `break visit`, `run`, `info locals`, `backtrace`, `next`, `continue`, `quit`. OS может требовать разрешение на debugging. При optimization некоторые locals будут unavailable или optimized out: это не означает, что исходный код не исполнялся корректно.

## Упражнения

1. Для каждого UB report найдите ошибочную строку и место рождения/освобождения allocation, если оно применимо.
2. Создайте исправленные копии в `src/exercises`. Для bounds определите допустимый index; для lifetime перенесите доступ до free; для overflow используйте checked operation.
3. Добавьте regression case, который отличает исправление от исходного дефекта, и проверьте ordinary и sanitized builds.

<details>
<summary>Самопроверка</summary>

`owner = NULL` не чинит aliases. Bounds проверяют перед доступом. UBSan может обнаружить overflow в тесте, но production API должен заранее предотвратить недопустимое вычисление. Успешный test покрывает конкретный сценарий, а не все возможные inputs.

</details>

**Книги:** Effective C, глава 11; Modern C, §§8.8, 15.1–15.6, 16.4.
