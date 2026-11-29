/*
 * intmax_t and uintmax_t can represent every value of the corresponding signed and unsigned C17 integer types,
 * but they are not arbitrary-precision like Python int. PRIdMAX is the printf format macro for intmax_t.
 */
#include <inttypes.h>
/*
 * CHAR_BIT is the number of bits in a C byte, usually 8. sizeof(char) is always 1 byte.
 * INT_MIN and INT_MAX bound int; UINT_MAX is the maximum unsigned int.
 * These are macros from limits.h, not variables. Clang expands CHAR_BIT to
 * __CHAR_BIT__, but application code should use the standard name CHAR_BIT.
 */
#include <limits.h>
/* This header provides bool, true, and false in C17. They are keywords in C23. */
#include <stdbool.h>
#include <stdio.h>

/*
 * static gives the function internal linkage.
 * out must point to a live, writable int; writing to *out stores the result for the caller.
 */
static bool add_int(int a, int b, int *out)
{
    /* Unlike Python integers, C int can overflow. Check before adding to avoid undefined behavior. */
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
    /* U makes this an unsigned int (%u). Unsigned arithmetic wraps: UINT_MAX + 1U == 0. */
    printf("unsigned wrap=%u\n", maximum + 1U);
    /*
     * Before arithmetic, unsigned char promotes to int or unsigned int.
     * Casting the result to uintmax_t matches %ju; it does not make the type arbitrary-precision.
     */
    printf("small + 1=%ju\n", (uintmax_t)(small + 1));
    /* Converting -1 to unsigned int is defined: it yields UINT_MAX rather than an exception. */
    printf("converted -1=%u\n", (unsigned int)-1);
    /* Adjacent string literals concatenate after PRIdMAX expands. The format depends on the implementation. */
    printf("intmax=%" PRIdMAX "\n", (intmax_t)INT_MAX);
    /* Pass &result so the function can write to the original int. */
    printf("add overflow rejected=%d\n", !add_int(INT_MAX, 1, &result));
    if (add_int(20, 22, &result)) {
        printf("sum=%d\n", result);
    }
    /* C integer division truncates toward zero: quotient -2, remainder -1. Python // rounds down. */
    printf("-7 / 3=%d, -7 %% 3=%d\n", -7 / 3, -7 % 3);
    /* Unsuffixed floating-point literals have type double; %.17g prints up to 17 significant digits. */
    printf("float: %.17g\n", 0.1 + 0.2);
    unsigned int flags = 0U;
    flags |= 1U << 3;
    printf("bit 3=%u\n", (flags >> 3) & 1U);
    return 0;
}
