#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 3;
    int *values = NULL;
    if (count > SIZE_MAX / sizeof *values) {
        return EXIT_FAILURE;
    }
    values = malloc(count * sizeof *values);
    if (values == NULL) {
        fputs("allocation failed\n", stderr);
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < count; ++i) {
        values[i] = (int)i + 1;
    }
    size_t larger = 6;
    if (larger > SIZE_MAX / sizeof *values) {
        free(values);
        return EXIT_FAILURE;
    }
    int *temporary = realloc(values, larger * sizeof *values);
    if (temporary == NULL) {
        free(values); /* The original allocation is still alive on failure. */
        return EXIT_FAILURE;
    }
    values = temporary; /* Old aliases must no longer be used. */
    for (size_t i = count; i < larger; ++i) {
        values[i] = 0;
    }
    printf("first=%d, last=%d, count=%zu\n", values[0], values[larger - 1], larger);
    free(values);
    values = NULL;
    free(values); /* free(NULL) is valid. */
    return EXIT_SUCCESS;
}
