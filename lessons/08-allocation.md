# 08. malloc / free, realloc и ownership

[Назад](07-lifetime.md) · [Курс](../README.md) · [Далее](09-strings.md)

**Цель:** выделять, увеличивать и освобождать storage с явным ownership и обработкой failure.

## Контракт allocation

`malloc(bytes)` из `<stdlib.h>` возвращает `void *` на uninitialized storage либо null pointer при неудаче. В C cast результата не нужен: `int *p = malloc(count * sizeof *p)`. Запись через `sizeof *p` связывает element size с типом pointer и не требует dereference во время вычисления размера.

Перед умножением убедитесь, что `count <= SIZE_MAX / sizeof *p`. Иначе unsigned wraparound может превратить большой запрос в маленький allocation. После `malloc` проверьте `p`, затем инициализируйте elements до первого чтения. Allocator обеспечивает alignment для fundamental alignment requirements; over-aligned types могут требовать `aligned_alloc` или platform API.

`calloc(count, size)` выделяет storage и обнуляет **bytes**. Для integer objects это даёт ноль; ISO C не обещает, что произвольный null pointer или floating zero имеет all-bits-zero representation. Для semantic initialization aggregate используйте `{0}` или assignment соответствующего значения. В переносимом allocator wrapper проверка произведения остаётся полезным явным контрактом.

## Owner и borrowed pointer

**Owner** отвечает за освобождение ресурса. **Borrowed pointer** временно даёт доступ к чужому object и не передаёт эту обязанность. C не кодирует ownership в type system: его нужно обозначить в API и соблюдать вручную.

```mermaid
stateDiagram-v2
    [*] --> Empty
    Empty --> Allocated: malloc success
    Allocated --> Initialized: записи в elements
    Initialized --> Initialized: чтение и запись в bounds
    Initialized --> Empty: free
    Allocated --> Empty: free
```

`free(p)` допустим для null pointer или корректного pointer на начало ещё живого allocation от совместимого allocator. Нельзя освобождать local array, interior pointer `p + 1` или один allocation дважды. После `free` все pointers на него и внутрь него непригодны для дальнейшего использования. `p = NULL` исправляет только состояние переменной `p`, не её aliases.

**Memory leak** возникает, когда живой allocation больше не будет освобождён, например последний owning pointer потерян. Leak сам по себе обычно не UB, но исчерпывает ресурсы. **Use-after-free** — обращение после окончания lifetime — UB.

## realloc как замена allocation

`realloc(p, new_bytes)` с ненулевым размером может перенести данные. Сохраняется содержимое первых `min(old_size, new_size)` bytes; добавленная часть не инициализируется. При failure исходный allocation жив. Поэтому сохраняем результат во временный pointer; иначе `p = realloc(p, ...)` может потерять единственного owner при возврате NULL.

При success старый allocation и его aliases больше не используем, даже если новый address выглядит тем же. Нельзя сравнивать сохранённый старый pointer с новым «для проверки переноса» после success. Сохраните нужные **индексы** заранее, затем получите pointers заново.

Zero-size allocation имеет особые правила. Для курса пустое состояние — `NULL` и длина/ёмкость 0; освобождение выполняется через `free`. `realloc(p, 0)` не используем: C17 имеет специальные implementation-defined варианты, C23 делает нулевой размер UB. У `aligned_alloc` есть дополнительный size/alignment контракт, включая кратность размера alignment в portable вызовах.

## Практика

[08_allocation.c](../src/08_allocation.c) создаёт три `int`, увеличивает allocation до шести и инициализирует новую часть.

```sh
make build/08_allocation
./build/08_allocation
```

Ожидаемый результат: `first=1, last=0, count=6`.

1. Отметьте на каждом return path, кто владеет allocation и где он освобождён.
2. Реализуйте `make_zeros(size_t count)` с документированным поведением для нуля и failure.
3. Спроектируйте, как сохранить «выбранный element» при росте vector, не сохраняя старый interior pointer.

<details>
<summary>Самопроверка</summary>

Храните index выбранного element, проверяйте его относительно новой длины и берите `new_data + index` после роста. NULL от `make_zeros(0)` можно считать пустым успехом, но caller должен различать его по count; альтернативно API может отдельно возвращать status и pointer.

</details>

**Книга:** глава 6, *Memory Management*, *Memory States*, *Flexible Array Members*. Полный dynamic array — в уроке 18.
