# 17. Callbacks, qualifiers и performance

[Назад](16-c23.md) · [Курс](../README.md) · [Далее](18-project.md)

**Цель:** передавать поведение через function pointer и понимать promises compiler-у.

## Function pointers

Declaration `int (*compare)(const void *, const void *)` описывает pointer на функцию, принимающую два generic object pointers и возвращающую `int`. Скобки вокруг `*compare` существенны: без них меняется смысл declaration. Вызов `compare(a, b)` использует сохранённую функцию; обычное function designator можно преобразовать в pointer на неё.

В Python callback может быть callable object или closure со state. Обычный C function pointer не хранит environment. Когда callback нужен state, API часто передаёт рядом `void *context`; его actual type, lifetime и ownership должны быть согласованы caller и callback. Standard `qsort` такого context argument не имеет, а platform варианты отличаются.

```mermaid
flowchart LR
    A["caller: array + count + element size"] --> Q["qsort"]
    P["function pointer: compare_ints"] --> Q
    Q --> C["callback получает addresses elements"]
    C --> R["negative / zero / positive"]
```

В [17_callbacks.c](../src/17_callbacks.c) callback преобразует `const void *` обратно в `const int *` и читает elements. Comparator возвращает negative/zero/positive согласно отношению порядка. `return a - b` опасен из-за signed overflow; `(a > b) - (a < b)` использует только −1, 0, 1. `qsort` не гарантирует stable ordering равных elements, а его имя не задаёт обязательный конкретный алгоритм.

## const, restrict, volatile, _Atomic

`const` ограничивает modification через соответствующий access path. **Restrict** — promise об access paths к изменяемым objects в определённом scope; compiler может использовать его для optimization. Это не allocation flag и не runtime проверка.

В учебной `copy_ints` контракт проще полного формального restrict rule: source и destination ranges не перекрываются. При соблюдении этого достаточного условия копирование корректно. В общем restrict не означает «никаких одинаковых addresses во всём приложении», а относится к accesses конкретного выполнения block и based-on pointer expressions. Нарушение обещания может дать UB.

**Volatile** сообщает, что accesses имеют особое значение для abstract machine / implementation, например при работе с hardware registers. Он не делает compound operation atomic и не синхронизирует threads. Не используйте `volatile` как замену mutex или atomics.

**_Atomic** и `<stdatomic.h>` задают atomic operations и memory-order contracts. Даже если отдельный CPU load выглядит неделимым, обычная конкурентная запись/чтение может нарушать C memory model. Для multi-field invariants обычно нужен mutex. Рабочий пример и happens-before будут в [уроке 19](19-threads-atomics.md).

## Performance после корректности

`inline` не требует inlining machine code. `restrict` не гарантирует ускорения. Выбирайте алгоритм и layout, затем измеряйте optimized build на representative inputs. Оценка времени на debug build, крошечном input или цикле, чей результат optimizer удалил, мало говорит о реальной задаче. `volatile` как искусственная защита benchmark меняет нагрузку и не заменяет хороший дизайн измерения.

Sequential array часто удобен для cache locality; linked structure добавляет indirection и allocations. Но реальные преимущества зависят от access pattern и размера данных. У vector геометрический рост уменьшает частоту reallocations; это будет практическая связь с complexity в следующем уроке.

## Практика

```sh
make build/17_callbacks
./build/17_callbacks
```

Ожидаемый результат: `-1 2 3`. `copy_ints` использует два разных arrays и соблюдает documented no-overlap contract.

1. Реализуйте comparator descending без вычитания исходных values.
2. Спроектируйте `for_each` с callback и context pointer; укажите, кто владеет context и можно ли его сохранять после return.
3. Объясните, почему замена `int counter` на `volatile int counter` не чинит concurrent `counter++`.

<details>
<summary>Самопроверка</summary>

Descending comparator: `(a < b) - (a > b)`. Для synchronous `for_each` удобно borrowed context, который callback не сохраняет; asynchronous API потребует другого lifetime contract. `counter++` — read-modify-write, а volatile не создаёт interthread synchronization.

</details>

**Книги:** Effective C, глава 2, *Type Qualifiers*; Modern C, §§11.4, 16.1–16.4, 18.1.5–18.1.6, 20–21.
