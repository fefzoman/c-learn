/*
 * intmax_t / uintmax_t — целые типы для всех знаковых / беззнаковых значений C17,
 * но не произвольной длины, как Python int. PRIdMAX — макрос формата для intmax_t.
 */
#include <inttypes.h>
/*
 * CHAR_BIT — число битов в байте C, обычно 8; sizeof(char) всегда 1 байт.
 * INT_MIN / INT_MAX — границы int; UINT_MAX — максимум unsigned int.
 * Это макросы из limits.h, не переменные. В Clang CHAR_BIT раскрывается в
 * __CHAR_BIT__, но в прикладном коде используют стандартное имя CHAR_BIT.
 */
#include <limits.h>
/* В C17 bool, true и false предоставляет этот заголовок; в C23 это ключевые слова. */
#include <stdbool.h>
#include <stdio.h>

/*
 * static ограничивает связывание функции этим файлом.
 * out должен указывать на живой изменяемый int; *out записывает результат вызывающей стороне.
 */
static bool add_int(int a, int b, int *out)
{
    /* В отличие от Python int, переполнение int — UB: проверять нужно до сложения. */
    if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b)) {
        return false;
    }
    *out = a + b;
    return true;
}

int main(void)
{
    unsigned int maximum = UINT_MAX;
    unsigned char small = 200;
    int result = 0;
    printf("CHAR_BIT=%d, INT_MIN=%d, INT_MAX=%d\n", CHAR_BIT, INT_MIN, INT_MAX);
    /* U задаёт unsigned int (%u). Его арифметика по модулю диапазона: UINT_MAX + 1U == 0. */
    printf("unsigned wrap=%u\n", maximum + 1U);
    /*
     * unsigned char перед арифметикой продвигается в int либо unsigned int.
     * Приведение результата к uintmax_t согласует его с %ju; длину числа оно не делает произвольной.
     */
    printf("small + 1=%ju\n", (uintmax_t)(small + 1));
    /* Преобразование -1 в unsigned int определено: получается UINT_MAX, а не исключение. */
    printf("converted -1=%u\n", (unsigned int)-1);
    /* Соседние строковые литералы объединяются после раскрытия PRIdMAX; формат зависит от реализации. */
    printf("intmax=%" PRIdMAX "\n", (intmax_t)INT_MAX);
    /* &result передаёт адрес: функция может изменить исходный int через указатель. */
    printf("add overflow rejected=%d\n", !add_int(INT_MAX, 1, &result));
    if (add_int(20, 22, &result)) {
        printf("sum=%d\n", result);
    }
    /* Деление целых C округляет к нулю: -2 и остаток -1; Python // округляет вниз. */
    printf("-7 / 3=%d, -7 %% 3=%d\n", -7 / 3, -7 % 3);
    /* Литералы без суффикса имеют тип double; %.17g показывает до 17 значащих цифр. */
    printf("float: %.17g\n", 0.1 + 0.2);
    unsigned int flags = 0U;
    flags |= 1U << 3;
    printf("bit 3=%u\n", (flags >> 3) & 1U);
    return 0;
}
