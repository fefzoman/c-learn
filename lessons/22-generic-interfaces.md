# 22. Вариативные интерфейсы и выбор по типу

[Назад](21-stream-formats.md) · [Курс](../README.md) · [Далее](23-storage-extensions.md)

Если сообщение должно содержать файл и номер строки вызова, обычная функция их не узнает. Если она принимает разные наборы аргументов, типы и конец списка тоже не передаются автоматически. Эти две задачи требуют разных механизмов.

## Передать место вызова и список аргументов

`__FILE__` и `__LINE__` подставляются там, где раскрывается макрос. `__func__` — не макрос, а имя текущей функции внутри её тела. Ниже `LOG(...)` передаёт контекст и один обязательный аргумент — формат. Поэтому вызов только с форматом работает и в C17. Когда после именованного параметра макроса нужен **необязательный** хвост, C23 позволяет поставить разделитель условно: `fmt __VA_OPT__(,) __VA_ARGS__`.

Вариативная функция начинает чтение через `va_start`, получает очередной аргумент через `va_arg` или передаёт список функции семейства `vprintf`, затем вызывает `va_end`. Список не сообщает число или типы элементов: их задаёт формат, счётчик или другой надёжный протокол. В хвосте `float` становится `double`, а малые целые проходят целочисленные продвижения. Например, прочитать переданный `float` нужно как `va_arg(ap, double)`, а не как `float`. Несовместимый тип или чтение за концом приводят к неопределённому поведению. Для двух независимых проходов нужен `va_copy` **до** потребления и отдельный `va_end` для копии.

Сохраните как `src/exercises/log.c`; соберите `cc -std=c17 src/exercises/log.c -o build/log`. Две строки должны содержать разные номера вызова.

~~~c
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static int log_at(const char *file, int line, const char *format, ...)
{
    if (fprintf(stderr, "%s:%d: ", file, line) < 0) {
        return 0;
    }
    va_list ap;
    va_start(ap, format);
    int written = vfprintf(stderr, format, ap);
    va_end(ap);
    return written >= 0 && fputc('\n', stderr) != EOF &&
           fflush(stderr) == 0;
}

#define LOG(...) log_at(__FILE__, __LINE__, __VA_ARGS__)

int main(void)
{
    return LOG("ready") && LOG("count=%d scale=%.1f", 3, 0.5f)
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Форматы передавайте как проверенные строки, а внешний текст — аргументом для `%s`. Собственный вариативный интерфейс не получает автоматически ту же диагностику формата, что `printf`. Если вид аргументов известен заранее, предпочтите массив с длиной или структуру.

## Выбрать реализацию, не вычисляя аргумент дважды

В [уроке 16](16-c23.md) `_Generic` выбирает выражение при трансляции. Удобно выбирать **имя функции**, а затем вызвать выбранную функцию один раз. Так обе ассоциации корректны при проверке типов, а выражение аргумента вычисляется только в вызове. Отсутствие `default` делает неподдерживаемый тип ошибкой трансляции, а не молчаливым преобразованием.

Сохраните как `src/exercises/zero.c`; соберите `cc -std=c17 src/exercises/zero.c -o build/zero`.

~~~c
#include <stdbool.h>
#include <stdlib.h>

static bool int_is_zero(int x) { return x == 0; }
static bool double_is_zero(double x) { return x == 0.0; }

#define IS_ZERO(expr) _Generic((expr), int: int_is_zero, \
                              double: double_is_zero)(expr)

int main(void)
{
    int i = 0;
    return IS_ZERO(i++) && i == 1 && IS_ZERO(0.0) && !IS_ZERO(0.25)
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Добавьте отдельный запуск с `IS_ZERO(0.0f)`: без ассоциации `float` компиляция должна отказать. Проверка на ноль здесь точная по назначению, а не сравнение результатов измерений с допуском.

Проследите раскрытие `IS_ZERO(i++)`: запись `i++` появится два раза, но первая — в управляющем выражении `_Generic`, которое проверяется по типу и не вычисляется. Выбирается `int_is_zero`, и лишь аргумент вызова увеличивает `i`. Не путайте «не вычисляется» с «не проверяется компилятором»: если написать в ассоциациях выражения, допустимые только для одного из типов аргумента, ошибка в невыбранной ассоциации всё равно может помешать сборке. Выбор имени функции оставляет в самих ассоциациях корректные выражения.

## Проверить буфер и подставить аргумент по умолчанию

Допустим, в отчёте нужно вывести целое число в символьный массив. Ошибка `sizeof(pointer)` здесь особенно опасна: функция получит не ёмкость буфера. У `&(array)` тип «указатель на массив», а у `&(pointer)` — «указатель на указатель». Используем это различие и отдельно выбираем функцию по типу числа, чтобы знаковое и беззнаковое значения попали в разные форматы.

Сохраните как `src/exercises/field.c` и соберите `cc -std=c17 src/exercises/field.c -o build/field`.

~~~c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int put_int(char *out, size_t cap, int value, int width)
{
    return snprintf(out, cap, "%*d", width, value);
}

static int put_uint(char *out, size_t cap, unsigned value, int width)
{
    return snprintf(out, cap, "%*u", width, value);
}

#define CHAR_CAP(out) _Generic(&(out), char (*)[sizeof(out)]: sizeof(out))
#define FIELD_WIDTH(out, value, width) \
    _Generic((value), int: put_int, unsigned: put_uint)((out), CHAR_CAP(out), \
                                                      (value), (width))
#define FIELD_DEFAULT(out, value) FIELD_WIDTH(out, value, 0)
#define FIELD_PICK(value, width_or_default, fn, ...) fn
#define FIELD(out, ...) \
    FIELD_PICK(__VA_ARGS__, FIELD_WIDTH, FIELD_DEFAULT, unused)(out, __VA_ARGS__)

int main(void)
{
    char text[8];
    int value = -2;
    if (FIELD(text, value++) != 2 || value != -1 || strcmp(text, "-2") != 0) {
        return EXIT_FAILURE;
    }
    if (FIELD(text, 7U, 4) != 4 || strcmp(text, "   7") != 0) {
        return EXIT_FAILURE;
    }
    int n = FIELD(text, 7U, 20);
    return n >= 0 && (size_t)n >= sizeof text ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

`FIELD_PICK` выбирает по числу аргументов после буфера: один — ширина 0, два — переданная ширина. Последний элемент `unused` оставляет непустой хвост `...` в обоих вызовах C17. Отдельный интерфейс с двумя именами был бы проще, если сокращённая форма редко нужна.

Макрос принимает изменяемый массив `char` фиксированного размера и число типа `int` или `unsigned`. Попробуйте передать `char *p = text; FIELD(p, 7)`, `FIELD(text, 7.0)` или массив `const char`: компилятор должен отвергнуть каждый вызов. В корректном вызове `value++` вычисляется один раз. Проверка типа и ёмкости не гарантирует, что результат поместится: контракт возврата по-прежнему как у `snprintf`. Для буфера, адрес и ёмкость которого известны только во время выполнения, передавайте их обычной функции явно.

## Выражение-блок и замыкание — разные расширения

Оболочка `do { ... } while (0)` даёт инструкцию, а не значение. В GNU C выражение `({ ...; result; })` получает значение последнего выражения, но не создаёт вызываемый объект. Clang Blocks, напротив, создаёт вызываемый объект: `^(int x) { return x + offset; }` захватывает обычную локальную `offset` по значению. Это два способа решить разные задачи; следующий пример намеренно не является ISO C.

На macOS сохраните как `src/exercises/local_expr.c` и соберите `clang -std=gnu17 -fblocks src/exercises/local_expr.c -o build/local_expr`. На другой системе для Blocks может понадобиться отдельная среда выполнения. Оба результата должны быть 42.

~~~c
#include <stdlib.h>

int main(void)
{
    int offset = 5;
    int calculated = ({
        int intermediate = 37;
        intermediate + offset;
    });
    int (^add_offset)(int) = ^(int value) { return value + offset; };
    offset = 0;
    return calculated == 42 && add_offset(37) == 42
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

При присваивании `offset = 0` уже захваченное значение не меняется. Здесь блок используется только в активной области: не сохраняйте такой блок для вызова после выхода без предусмотренного средой копирования и управления временем жизни. Лямбда с явным списком захватов, например `[offset = 5](int x) { return x + offset; }`, иллюстрирует ту же задачу в C++, но не входит в C23. Переносимая замена в C — именованная функция и указатель на контекст из [урока 17](17-callbacks-qualifiers.md).

[Спецификация Clang Blocks](https://clang.llvm.org/docs/BlockLanguageSpec.html) · [Документация GCC по выражениям-инструкциям](https://gcc.gnu.org/onlinedocs/gcc/Statement-Exprs.html)

**Книги:** Modern C, §§17.2–17.5, 18.1.4, 18.1.7, 18.2–18.4; Effective C, глава 9, *Macro Replacement*, *Type-Generic Macros*, *Predefined Macros*.
