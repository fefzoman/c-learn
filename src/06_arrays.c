#include <stddef.h>
#include <stdio.h>

/* The pointer carries no length. The caller supplies count accessible elements, with sums that fit in int. */
static int sum(const int *values, size_t count)
{
    int result = 0;
    for (size_t i = 0; i < count; ++i) {
        result += values[i];
    }
    return result;
}

int main(void)
{
    int values[] = {10, 20, 30};
    /* This only works for an array. The size of a pointer does not tell you the length of a sequence. */
    size_t count = sizeof values / sizeof values[0];
    /* Array-to-pointer conversion (array decay) does not carry the array length. */
    int *element = values;
    /* &values points to the whole array. Its stride is three ints, not one. */
    int (*whole)[3] = &values;
    printf("count=%zu, array bytes=%zu, pointer bytes=%zu\n", count, sizeof values, sizeof element);
    printf("element stride=%zu, array stride=%zu\n", sizeof *element, sizeof *whole);
    /* You can form a one-past pointer but not dereference it. The difference has type ptrdiff_t (%td). */
    printf("sum=%d, distance=%td\n", sum(values, count), (values + count) - values);
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};
    /* A two-dimensional array decays to a pointer to a row, not to int **. */
    int (*row)[3] = matrix;
    printf("matrix[1][2]=%d, row bytes=%zu\n", row[1][2], sizeof *row);
    return 0;
}
