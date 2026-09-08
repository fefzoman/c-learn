# 06. Arrays, array decay и pointer arithmetic

[Назад](05-pointers.md) · [Курс](../README.md) · [Далее](07-lifetime.md)

**Цель:** передавать последовательность как pointer плюс длина, сохраняя bounds и правильный stride.

## Array является object

`int values[3] = {10, 20, 30}` создаёт один array object из трёх непрерывно расположенных `int` elements. Это не Python `list`: нет автоматического роста, скрытой длины, ссылок на произвольные Python objects или проверки индекса при доступе.

В большинстве expressions array преобразуется в pointer на первый element — **array decay**. Тип и размер array при этом не «изменяются навсегда»; преобразование происходит в конкретном expression. В важных исключениях decay нет: operand `sizeof`, operand unary `&`, string literal при инициализации character array. У C23 есть дополнительные type-query contexts, не требующие такого преобразования.

| Expression для `int values[3]` | Тип / смысл |
|---|---|
| `values` в вызове функции | `int *`, pointer на первый element |
| `&values[0]` | `int *` |
| `&values` | `int (*)[3]`, pointer на весь array |
| `sizeof values` | `3 * sizeof(int)` bytes |
| `sizeof values / sizeof values[0]` | 3, пока `values` действительно array |

```mermaid
flowchart LR
    P["int *p = values"] --> A["values[0]: 10"]
    A --- B["values[1]: 20"]
    B --- C["values[2]: 30"]
    C --- E["one-past: только граница"]
```

## Function parameters и длина

В parameter declaration запись `int a[3]` **adjusted** до pointer type. Функция не получает копию array и не узнаёт его длину. `sizeof a` внутри такой функции даст размер pointer. Это отдельное правило parameter adjustment, тесно связанное с decay при вызове.

Удобный контракт: `sum(const int *values, size_t count)`. Caller гарантирует доступность `count` инициализированных elements, callee гарантирует отсутствие записи через этот pointer. `const` не проверяет bounds. В нашем примере caller также гарантирует отсутствие overflow суммы. Для пустой последовательности можно разрешить `NULL, 0`, если функция не выполняет dereference и arithmetic над NULL.

## Arithmetic имеет границы

`p + 1` продвигает pointer на один element его pointed-to type. `a[i]` определяется через `*(a + i)`. Можно получить pointer **one-past** — сразу после последнего element — для конца диапазона, но нельзя dereference его. Формирование pointer ещё дальше уже нарушает правила, даже до чтения.

Вычитание pointers допустимо для elements одного array и one-past; результат — число elements с типом `ptrdiff_t`, если разность представима. Печать — `%td`. Для обычного обхода используйте сравнения внутри одного array. Relational comparison случайных allocations не задаёт переносимый порядок памяти.

`int matrix[2][3]` — array из двух arrays по три `int`. После decay тип — `int (*)[3]`, **не `int **`**. Row stride равен `3 * sizeof(int)`. Не обходите весь nested array через pointer из первого ряда с выходом за границы этого subarray; используйте два индекса либо соответствующий pointer-to-row.

## Практика

[06_arrays.c](../src/06_arrays.c):

```sh
make build/06_arrays
./build/06_arrays
```

Ожидайте count 3, sum 60, distance 3, `matrix[1][2]=6`. Числа bytes зависят от implementation.

1. Реализуйте поиск максимума с output parameter и отказом для пустого array.
2. Нарисуйте Mermaid для `int (*row)[3]`: на какой object указывает `row + 1`?
3. Объясните, почему `sizeof(p) / sizeof(p[0])` не вычисляет длину allocation.

<details>
<summary>Самопроверка</summary>

Pointer не хранит длину. `row + 1` указывает на следующий array из трёх `int`, а не на следующий `int`. Пустой input не имеет максимума; результат `0` как sentinel был бы неоднозначен. Рабочий API такого поиска есть в уроке 15.

</details>

**Книга:** глава 2, *Array*; глава 4, *sizeof Operator*, *Pointer Arithmetic*.
