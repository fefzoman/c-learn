# 07. Scope, object lifetime, stack frame и heap

[Назад](06-arrays.md) · [Курс](../README.md) · [Далее](08-allocation.md)

**Цель:** определять, существует ли object в точке доступа, независимо от видимости имени.

## Три разных вопроса

**Scope** определяет, где в исходном коде виден identifier. **Storage duration** задаёт категорию продолжительности существования storage. **Object lifetime** — интервал выполнения, когда object существует и его storage гарантированно доступно. **Linkage** отвечает на четвёртый вопрос: обозначают ли declarations в разных местах одну entity; его разберём при сборке.

В Python reference обычно удерживает object живым согласно модели управления памятью runtime. В C сохранение pointer **не продлевает lifetime** target. Когда lifetime закончился, старый pointer не даёт права доступа, даже если bytes визуально остались прежними.

| Storage duration | Типичный случай | Когда заканчивается lifetime |
|---|---|---|
| automatic | Локальная переменная без `static`, parameter | При выходе из соответствующего block |
| static | File-scope object или local `static` | При завершении программы |
| allocated | Object в storage от `malloc` | При `free` либо успешном `realloc` старого allocation |
| thread | `_Thread_local` в C17 | При завершении соответствующего thread |

Таблица automatic случая относится к обычным non-VLA objects; для VLA начало lifetime связано с выполнением declaration. Recursive вход создаёт новый instance automatic object. Object со static duration и без explicit initializer получает zero initialization: arithmetic zero, null pointers и соответствующую рекурсивную инициализацию aggregate. Неинициализированный automatic scalar не получает этого свойства.

## Stack и heap — модель implementation

Обычный **stack frame** содержит данные конкретного function call: часть locals, сохранённые registers, сведения для return и другое по ABI. При recursion активны несколько frames. Optimizer может убрать frame, встроить функцию или разместить переменную в register. ISO C не требует физического stack и не задаёт направление его роста.

**Heap** — привычное имя области / механизма dynamic allocation. `malloc` может использовать allocator arenas, mappings и caches. `free` возвращает allocation allocator-у, но не обязан немедленно уменьшить использование памяти процесса, видимое ОС.

```mermaid
flowchart TD
    M["main: automatic pointer p"] --> H["allocated object: до free"]
    M --> F["visit depth 2: local"]
    F --> G["visit depth 1: другой local"]
    G --> J["visit depth 0: третий local"]
    S["static counter: всё выполнение"]
```

Возврат `&local` из функции не сохраняет local. После return caller не может использовать этот pointer как pointer на живой object. Возвращайте значение, записывайте в caller-owned storage или возвращайте allocation с договорённостью, кто вызывает `free`.

Local `static` переживает return, но это создаёт shared state: повторные и concurrent вызовы требуют отдельного дизайна. Это не универсальная замена allocation.

## Практика

[07_lifetime.c](../src/07_lifetime.c) печатает addresses locals в трёх recursive вызовах и последовательные значения static counter.

```sh
make build/07_lifetime
./build/07_lifetime
```

Ожидайте `ids=1,2`, входы depth 2→1→0 и выходы 0→1→2. Не делайте вывод о гарантированном направлении роста stack по этому запуску.

1. Уберите `static`, добавив initializer `counter = 0U`. Предскажите IDs.
2. Нарисуйте lifetimes для функции, которая возвращает pointer от `malloc`.
3. Может ли имя быть вне scope, а object оставаться живым? Приведите пример.

<details>
<summary>Самопроверка</summary>

Automatic counter заново равен нулю при каждом вызове, поэтому IDs станут 1,1. Local pointer в allocating функции исчезает, а allocation остаётся у caller. Local `static` существует даже когда его имя недоступно из других функций.

</details>

**Книга:** глава 2, *Scope*, *Storage Duration*, *Storage Class*; глава 6, *The Heap and Memory Managers*.
