#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b); /* a - b could overflow. */
}

/* Contract: destination and source arrays do not overlap; count elements each. */
static void copy_ints(int *restrict destination, const int *restrict source, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}

int main(void)
{
    int source[] = {3, -1, 2};
    int sorted[3];
    size_t count = sizeof source / sizeof source[0];
    copy_ints(sorted, source, count);
    int (*compare)(const void *, const void *) = compare_ints;
    qsort(sorted, count, sizeof sorted[0], compare);
    for (size_t i = 0; i < count; ++i) {
        printf("%d%s", sorted[i], i + 1 == count ? "\n" : " ");
    }
    return 0;
}
