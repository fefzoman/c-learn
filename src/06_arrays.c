#include <stddef.h>
#include <stdio.h>

static int sum(const int *values, size_t count)
{
    int result = 0; /* Inputs in this demo cannot overflow int. */
    for (size_t i = 0; i < count; ++i) {
        result += values[i];
    }
    return result;
}

int main(void)
{
    int values[] = {10, 20, 30};
    size_t count = sizeof values / sizeof values[0];
    int *element = values;
    int (*whole)[3] = &values;
    printf("count=%zu, array bytes=%zu, pointer bytes=%zu\n", count, sizeof values, sizeof element);
    printf("element stride=%zu, array stride=%zu\n", sizeof *element, sizeof *whole);
    printf("sum=%d, distance=%td\n", sum(values, count), (values + count) - values);
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int (*row)[3] = matrix;
    printf("matrix[1][2]=%d, row bytes=%zu\n", row[1][2], sizeof *row);
    return 0;
}
