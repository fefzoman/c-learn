#include <limits.h>
#include <stdckdint.h>
#include <stdio.h>

int main(void)
{
    int result = 0;
    if (ckd_add(&result, INT_MAX, 1)) {
        puts("overflow detected");
    } else {
        return 1;
    }
    if (ckd_mul(&result, 6, 7)) {
        return 1;
    }
    printf("product=%d\n", result);
    return 0;
}
