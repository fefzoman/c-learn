#include <limits.h>
/* The C23 macros ckd_add, ckd_sub, and ckd_mul report overflow without signed arithmetic's undefined behavior. */
#include <stdckdint.h>
#include <stdio.h>

int main(void)
{
    int result = 0;
    /* The type of *(&result), int, determines the range. true means overflow, not success. */
    if (ckd_add(&result, INT_MAX, 1)) {
        puts("overflow detected");
    } else {
        return 1;
    }
    /* The macro writes to the output object; after overflow, do not treat it as the exact mathematical result. */
    if (ckd_mul(&result, 6, 7)) {
        return 1;
    }
    printf("product=%d\n", result);
    return 0;
}
