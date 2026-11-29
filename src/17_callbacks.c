#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* qsort passes element addresses without type information; these addresses point to int objects. */
static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    /* a - b could overflow int. Subtracting the comparison results safely yields -1, 0, or 1. */
    return (a > b) - (a < b);
}

/* Provide count accessible elements in non-overlapping ranges. restrict is a promise, not a check. */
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
    /* A function pointer does not carry a closure's environment. Its parameter and return types must match. */
    int (*compare)(const void *, const void *) = compare_ints;
    /* Pass the count and element size explicitly; the array pointer carries neither. */
    qsort(sorted, count, sizeof sorted[0], compare);
    for (size_t i = 0; i < count; ++i) {
        printf("%d%s", sorted[i], i + 1 == count ? "\n" : " ");
    }
    return 0;
}
