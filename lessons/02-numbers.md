# 02. Integers, representation и conversions

[Назад](01-model-and-tools.md) · [Курс](../README.md) · [Далее](03-expressions.md)

**Цель:** отличать математическое число, его тип и object representation; предотвращать overflow до вычисления.

## Размер и представление

`sizeof(char) == 1` всегда. Но C byte содержит `CHAR_BIT` bits, не обязательно восемь; минимум — восемь. `sizeof` считает C bytes. Для `int` гарантирован как минимум диапазон −32767…32767, а не ровно 32 bits. Фактические границы берите из `<limits.h>`: `INT_MIN`, `INT_MAX`, `UINT_MAX`. `char`, `signed char` и `unsigned char` — три разных типа; signedness простого `char` зависит от implementation.

Для N value bits unsigned integer представляет 0…2ᴺ−1. Unsigned arithmetic выполняется modulo 2ᴺ: `UINT_MAX + 1U` даёт 0. Это определённое поведение, но wraparound размера buffer всё равно может быть логической ошибкой.

**Two's complement** кодирует отрицательное число x как 2ᴺ+x. В модели с восемью bits: 5 → `00000101`, −5 → `11111011`, диапазон −128…127. Это пример восьмибитного типа, не утверждение о размере `int`. C23 требует two's complement для signed integers; C17 допускает и другие representations. **Signed arithmetic overflow остаётся undefined behavior и в C23.**

```mermaid
flowchart LR
    A["Математическое значение: -5"] --> B["Тип: signed, N value/sign bits"]
    B --> C["Representation: two's complement"]
    C --> D["Порядок bytes: endianness"]
```

Endianness определяет порядок bytes многобайтового значения; он не меняет само значение и не совпадает с signedness. Некоторые типы могут иметь padding bits. `<stdint.h>` даёт `int32_t`, `uint64_t` и другие exact-width типы, **если implementation их предоставляет**. `int_least32_t` задаёт минимальную ширину. Для размеров объектов используйте `size_t`, для печати fixed-width типов — macros из `<inttypes.h>`, например `PRId32`.

## Тип выражения важнее типа результата

**Integer promotions:** малые integer types обычно переходят в `int`, а если их диапазон там не помещается — в `unsigned int`. Затем **usual arithmetic conversions** приводят операнды к общему типу. Например, в `-1 < 1U` значение −1 преобразуется в `unsigned int`, и сравнение ложно. Правило «unsigned всегда побеждает» слишком грубое: учитываются rank типов и представимость значений.

Присваивание результата в более широкий тип не расширяет уже выполненную арифметику. В выражении `long result = a * b` два операнда `int` сначала умножаются как `int`. Cast одного операнда перед умножением может изменить тип операции, но и новый тип имеет пределы. Cast сам по себе не проверяет диапазон.

Перед сложением signed `a + b` проверьте: при `b > 0` должно быть `a <= INT_MAX - b`; при `b < 0` — `a >= INT_MIN - b`. Проверять overflow по уже вычисленному signed результату поздно. В [02_integers.c](../src/02_integers.c) это делает `add_int`; пока читайте `*out` как запись результата через pointer — механизм будет в уроке 05.

## Операции, знакомые по Python

Integer division в C округляет к нулю: `-7 / 3 == -2`, `-7 % 3 == -1`. Python `//` округляет вниз. Деление на ноль — UB; `INT_MIN / -1` также UB, если результат не представим в `int`.

Для bit masks используйте unsigned: `|` устанавливает bits, `&` выделяет, `^` переключает, `~` инвертирует. Shift count должен быть неотрицательным и меньше ширины promoted left operand. Сдвиги signed значений имеют дополнительные ограничения; для переносимого bit manipulation их избегайте.

`float`, `double`, `long double` — конечные приближённые модели. На обычных IEEE 754 платформах Python `float` близок к C `double`, однако ISO C не требует одного представления везде. Decimal `0.1` обычно не представляется точно в binary. Для измерений задавайте допустимую absolute/relative error; универсального epsilon нет. NaN не равен самому себе на IEEE платформах. Границы и precision описаны в `<float.h>`, классификация — в `<math.h>`.

## Практика и упражнения

```sh
make build/02_integers
./build/02_integers
```

Предскажите `unsigned wrap=0`, `sum=42`, отказ от `INT_MAX + 1` и результат отрицательного деления. Последние цифры floating-point вывода зависят от модели implementation.

1. Добавьте в `src/exercises` проверяемое умножение неотрицательных размеров: сначала сравнение с `SIZE_MAX / element_size`, затем операция. Отдельно обработайте нулевой размер элемента.
2. Объясните, почему `size_t n = 0; n - 1` не равно −1 в типе `size_t`.
3. Расширьте проверки `add_int` случаями `INT_MIN + (-1)`, `INT_MIN + 1`, `INT_MAX + 0`.

<details>
<summary>Самопроверка</summary>

Размеры используют unsigned тип; при вычитании из нуля получается wraparound. В трёх проверках сложения результаты: отказ, `INT_MIN + 1`, `INT_MAX`. Перед делением на `element_size` нужно исключить ноль. Для allocation обычно разумнее явно отвергать нулевые размеры либо возвращать документированное пустое состояние.

</details>

**Книга:** глава 3, *Integers*, *Arithmetic Conversion*, *Floating-Point Representation*; глава 4, *Bitwise Operators*; Appendix, *Integer Types and Representations*.
