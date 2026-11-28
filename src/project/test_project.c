#include "intvec.h"
#include "parse.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Свой макрос не отключается через NDEBUG, в отличие от assert.
 * #condition превращает аргумент в строку, __LINE__ даёт номер строки вызова;
 * обратная косая черта продолжает определение макроса на следующей строке.
 */
#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "check failed at line %d: %s\n", __LINE__, #condition); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

int main(void)
{
    int value = 123;
    const char *invalid[] = {"", " ", "12x", "0x10", "1 2", "--1", "99999999999999999999999999999999999999999999999999999999"};
    for (size_t i = 0; i < sizeof invalid / sizeof invalid[0]; ++i) {
        CHECK(!parse_int(invalid[i], &value));
        CHECK(value == 123);
    }
    CHECK(parse_int(" \t-42\n", &value) && value == -42);
    CHECK(parse_int("+0", &value) && value == 0);
    /* CHAR_BIT — биты в байте C. Числа имеют конечную ширину; буфер учитывает знак и NUL. */
    char buffer[sizeof(int) * CHAR_BIT + 3];
    int written = snprintf(buffer, sizeof buffer, "%d", INT_MIN);
    CHECK(written > 0 && (size_t)written < sizeof buffer);
    CHECK(parse_int(buffer, &value) && value == INT_MIN);
    written = snprintf(buffer, sizeof buffer, "%d", INT_MAX);
    CHECK(written > 0 && (size_t)written < sizeof buffer);
    CHECK(parse_int(buffer, &value) && value == INT_MAX);
    /* Соотношение диапазонов long и int зависит от модели данных платформы, не от Python-подобной длины числа. */
    if (LONG_MAX > INT_MAX) {
        char wider[sizeof(long) * CHAR_BIT + 3];
        written = snprintf(wider, sizeof wider, "%ld", LONG_MAX);
        CHECK(written > 0 && (size_t)written < sizeof wider);
        CHECK(!parse_int(wider, &value));
        CHECK(value == INT_MAX);
    }
    IntVec v = {0};
    for (int i = 0; i < 1000; ++i) {
        CHECK(intvec_push(&v, i));
        CHECK(v.len == (size_t)i + 1 && v.len <= v.cap);
    }
    for (size_t i = 0; i < v.len; ++i) {
        CHECK(v.data[i] == (int)i);
    }
    intvec_destroy(&v);
    CHECK(v.data == NULL && v.len == 0 && v.cap == 0);
    intvec_destroy(&v);
    CHECK(intvec_push(&v, 42) && v.data[0] == 42);
    intvec_destroy(&v);
    puts("project checks passed");
    return EXIT_SUCCESS;
}
