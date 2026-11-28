# 23. Размер во время выполнения, выравнивание и дополнения C23

[Назад](22-generic-interfaces.md) · [Курс](../README.md) · [Далее](24-control-concurrency.md)

Для прямоугольной таблицы ширина может стать известной только после запуска. Отдельный вопрос — где живут её элементы: тип с размером времени выполнения не требует выделять сам массив на стеке.

## Размер как часть типа

В объявлении `int a[rows][cols]` с размерами времени выполнения создаётся VLA (variable-length array). Размеры должны быть положительными при вычислении; большой автоматический VLA не даёт проверяемого отказа, как `malloc`. Не создавайте его напрямую из недоверенного значения. В C17 поддержка типов с переменным размером может отсутствовать (`__STDC_NO_VLA__`); в C23 типы с переменным размером обязательны, но автоматические VLA по-прежнему могут не поддерживаться.

В примере память динамическая, а `int (*matrix)[cols]` — указатель на строку известной **во время выполнения** ширины. Это кодирует правильный шаг при `matrix[r][c]` без отдельного массива указателей. Прежде чем вычислять такой тип и выделять память, проверяем произведения. Сохраните как `src/exercises/rows.c`; соберите `cc -std=c17 src/exercises/rows.c -o build/rows` на реализации с поддержкой этих типов.

~~~c
#include <stdint.h>
#include <stdlib.h>

static int check_matrix(size_t rows, size_t cols)
{
    if (rows < 2 || cols < 2 || cols > SIZE_MAX / sizeof(int) ||
        rows > SIZE_MAX / (cols * sizeof(int))) {
        return 0;
    }
    int (*matrix)[cols] = malloc(rows * sizeof *matrix);
    if (matrix == NULL) {
        return 0;
    }
    matrix[0][1] = 17;
    matrix[1][0] = 42;
    int ok = sizeof *matrix == cols * sizeof(int) &&
             matrix[0][1] == 17 && matrix[1][0] == 42;
    free(matrix);
    return ok;
}

int main(void)
{
    return check_matrix(2, 3) && !check_matrix(2, 0) &&
           !check_matrix(2, SIZE_MAX) ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Для реализации C17 без этих типов используйте один динамический массив и индекс `row * cols + col` после тех же проверок размеров и границ. `alloca` — не ISO C: память обычно живёт до возврата из функции, не освобождается через `free`, а исчерпание стека не даёт переносимого способа восстановления. Поэтому она не заменяет проверяемое динамическое выделение.

## Подобрать пару выделения и освобождения

| Интерфейс | Когда применять | Существенный контракт |
|---|---|---|
| `aligned_alloc(alignment, bytes)` (ISO C11) | Тип или устройство требует повышенного выравнивания | Выравнивание должно поддерживаться реализацией, размер выбирайте кратным ему. Проверьте NULL; обычный `free` подходит |
| `reallocarray(p, count, size)` (POSIX.1-2024, не ISO C) | Выделение массива с проверкой произведения | Для ненулевых размеров при отказе прежний блок остаётся жив; используйте временный указатель как в [уроке 08](08-allocation.md). Наличие заголовка и функции проверяйте на целевой платформе |
| `free_sized(p, bytes)` (C23) | Известен исходный размер запроса к `malloc`, `calloc` или `realloc` | Нужен точный запрошенный размер, а не используемая длина или фактический размер блока. Если не можете его доказать, используйте `free` |
| `free_aligned_sized(p, alignment, bytes)` (C23) | Известны исходные аргументы `aligned_alloc` | Нужны оба точных значения; не смешивайте два варианта sized free |

Сохраните как `src/exercises/aligned.c` и соберите `cc -std=c17 src/exercises/aligned.c -o build/aligned` на платформе, поддерживающей выравнивание 64. Пример запрашивает 128 байтов для 65 байтов данных. При расчёте из входного размера сначала проверьте сложение до округления; в `free_aligned_sized` передают 128, а не 65.

~~~c
#include <stdlib.h>
#include <string.h>

int main(void)
{
    enum { ALIGNMENT = 64, CAPACITY = 128, USED = 65 };
    unsigned char *bytes = aligned_alloc(ALIGNMENT, CAPACITY);
    if (bytes == NULL) {
        return EXIT_FAILURE;
    }
    memset(bytes, 1, USED);
    int ok = bytes[USED - 1] == 1;
    free(bytes);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

На платформе с `uintptr_t` и обычным линейным представлением адресов дополнительно проверьте остаток от деления представления адреса на 64.

## Фиксированный тип перечисления

В C23 запись `enum Kind : unsigned char { KIND_DATA = 1, KIND_END = 2 };` задаёт базовый тип явно. Проверьте это отдельной сборкой:

~~~c
#include <stdlib.h>

enum Kind : unsigned char { KIND_DATA = 1, KIND_END = 2 };
static_assert(sizeof(enum Kind) == sizeof(unsigned char));

int main(void)
{
    enum Kind valid = KIND_DATA;
    unsigned char input = 3;
    return valid == KIND_DATA && input != KIND_DATA && input != KIND_END
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Сохраните как `src/exercises/kind.c` и соберите `cc -std=c23 src/exercises/kind.c -o build/kind`. Значение из файла всё равно проверяют по списку допустимых меток, а формат передачи описывают отдельно, как в [уроке 21](21-stream-formats.md). Фиксированный тип не превращает перечисление в валидатор и не задаёт ABI всей структуры.

Краткие возможности [урока 16](16-c23.md) удобно проверять по одной: соберите `auto width = 9U` рядом с `typeof_unqual(width) copy = width`, а затем используйте `constexpr unsigned bits = 9` как ширину `unsigned _BitInt(bits)`. Проверьте отдельно библиотечную операцию `stdc_count_ones(0x81U)` из `<stdbit.h>` (ожидается 2) и вставку файла через `#embed` в инициализатор массива, сверив его размер с исходным файлом. Проверьте также, предупреждает ли компилятор об игнорировании результата функции с `[[nodiscard]]`; отсутствие предупреждения не делает её контракт необязательным. Синтаксис может работать, даже когда в SDK нет `<stdbit.h>` и sized free; не делайте эти пробы условиями сборки основного курса.

**Книги:** Effective C, главы 2, 6 и приложение C23; Modern C, §§5.6.5, 5.7.7, 6.1, 13.1, 18.3, приложения B–C. **Спецификация:** [POSIX reallocarray](https://pubs.opengroup.org/onlinepubs/9799919799/functions/reallocarray.html).
