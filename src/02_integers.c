#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

static bool add_int(int a, int b, int *out)
{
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
    printf("unsigned wrap=%u\n", maximum + 1U);
    printf("small + 1=%ju\n", (uintmax_t)(small + 1));
    printf("converted -1=%u\n", (unsigned int)-1);
    printf("intmax=%" PRIdMAX "\n", (intmax_t)INT_MAX);
    printf("add overflow rejected=%d\n", !add_int(INT_MAX, 1, &result));
    if (add_int(20, 22, &result)) {
        printf("sum=%d\n", result);
    }
    printf("-7 / 3=%d, -7 %% 3=%d\n", -7 / 3, -7 % 3);
    printf("float: %.17g\n", 0.1 + 0.2);
    unsigned int flags = 0U;
    flags |= 1U << 3;
    printf("bit 3=%u\n", (flags >> 3) & 1U);
    return 0;
}
