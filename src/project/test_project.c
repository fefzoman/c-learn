#include "intvec.h"
#include "parse.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Unlike assert, this macro is not disabled by NDEBUG.
 * #condition stringifies the argument and __LINE__ gives the call-site line number.
 * A trailing backslash continues the macro definition on the next line.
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
    /* CHAR_BIT is the number of bits in a C byte. The buffer includes room for a sign and NUL. */
    char buffer[sizeof(int) * CHAR_BIT + 3];
    int written = snprintf(buffer, sizeof buffer, "%d", INT_MIN);
    CHECK(written > 0 && (size_t)written < sizeof buffer);
    CHECK(parse_int(buffer, &value) && value == INT_MIN);
    written = snprintf(buffer, sizeof buffer, "%d", INT_MAX);
    CHECK(written > 0 && (size_t)written < sizeof buffer);
    CHECK(parse_int(buffer, &value) && value == INT_MAX);
    /* The ranges of long and int depend on the platform's data model. Neither is arbitrary-precision like Python int. */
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
