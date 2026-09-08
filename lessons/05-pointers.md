# 05. Pointers, indirection и const

[Назад](04-objects-addresses.md) · [Курс](../README.md) · [Далее](06-arrays.md)

**Цель:** читать pointer declarations и явно задавать доступ к чужим objects.

## Pointer — типизированное значение

`int *p = &a` объявляет **pointer to int**. `&a` получает address, `*p` выполняет **dereference / indirection** и обозначает target object. Выражение `*p = 9` записывает 9 в этот object. Символ `*` в declaration и в expression играет разные роли.

**Lvalue** — expression, обозначающее object; `a` и `*p` могут быть modifiable lvalues. Вычислить expression и прочитать хранимое значение — не всегда одна операция: левая сторона assignment прежде всего определяет место записи.

Declaration `int *p, q` создаёт один pointer и один `int`. Для ясности объявляйте их отдельно. Ненулевой pointer ещё не доказывает, что dereference допустим: нужны правильные target type и alignment, действующий object lifetime, корректные bounds и право чтения/записи.

**Null pointer** не указывает ни на object, ни на function. В C17 обычно используем `NULL`; в C23 есть `nullptr`. Dereference null pointer — UB. Нулевое значение pointer не означает, что его object representation обязано состоять из нулевых bytes.

## Изменение данных и изменение pointer

В [05_pointers.c](../src/05_pointers.c) `swap(int *left, int *right)` получает копии двух addresses и меняет original objects через dereference. Это всё ещё pass by value. Сам assignment `left = right` внутри функции изменил бы лишь её локальный pointer.

Чтобы изменить pointer вызывающей стороны, `redirect` получает `int **slot`: pointer на pointer object. Запись `*slot = target` меняет хранящийся в этом object pointer value. Такой output parameter часто встречается в C API.

```mermaid
flowchart LR
    S["slot: int **"] --> P["p: int *"]
    P --> A["a: int"]
    T["target: int *"] --> B["b: int"]
    P -. "после redirect" .-> B
```

## const и void pointer

| Declaration | Что запрещено через это имя |
|---|---|
| `const int *p` | Изменять target через `*p`; сам `p` можно переназначать |
| `int *const p` | Переназначать `p`; target можно менять |
| `const int *const p` | Обе операции |

`const` view не делает исходный mutable object глобально immutable: другой alias может его изменить. Если сам object был определён как `const`, попытка изменить его после удаления qualifier cast-ом — UB. Cast не меняет контракт object.

`void *` — generic **object pointer**. В C object pointer можно преобразовать в `void *` и обратно с сохранением равенства. Через `void *` нельзя прямо читать значение или делать portable pointer arithmetic: нет размера element type. Function pointer — отдельная категория; не переносите на него эти гарантии.

## Практика

```sh
make build/05_pointers
./build/05_pointers
```

После `swap`: `a=20, b=10, view=20`. Затем `fixed` меняет `b` на 30, `redirect` направляет `p` на `b`, и получаем `redirected=30`.

1. Реализуйте `try_increment(int *value)`: отвергайте `NULL` и `INT_MAX`, иначе увеличивайте значение. Возвращайте `bool`.
2. В копии примера замените тело `swap` на обмен локальных pointers. Объясните, почему caller ничего не заметил.
3. Найдите два разных lifetime в паре «локальный pointer на object из heap».

<details>
<summary>Самопроверка</summary>

`try_increment` сначала проверяет pointer, затем значение, затем изменяет object. Локальный pointer может исчезнуть при return, а allocation продолжит существовать до `free`. Обратная ситуация тоже возможна: pointer variable ещё существует, а target уже освобождён.

</details>

**Книга:** глава 2, *Swapping Values*, *Pointer*, *const*.
