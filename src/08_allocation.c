/* SIZE_MAX is the maximum of the unsigned size type size_t, not the amount of free memory. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 3;
    int *values = NULL;
    /* Unsigned multiplication can wrap. sizeof *values does not dereference the null pointer. */
    if (count > SIZE_MAX / sizeof *values) {
        return EXIT_FAILURE;
    }
    /* malloc returns uninitialized memory or NULL. C does not require a cast from void * to int *. */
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
    /*
     * If realloc fails, the old block stays alive. Assigning directly to values would lose its address.
     * On success, old pointers are invalid, even if the numerical address is unchanged.
     */
    int *temporary = realloc(values, larger * sizeof *values);
    if (temporary == NULL) {
        free(values);
        return EXIT_FAILURE;
    }
    values = temporary;
    /* The extra memory from realloc is not automatically initialized. */
    for (size_t i = count; i < larger; ++i) {
        values[i] = 0;
    }
    printf("first=%d, last=%d, count=%zu\n", values[0], values[larger - 1], larger);
    /* free ends the block's lifetime. Assigning NULL does not fix other copies of the old pointer. */
    free(values);
    values = NULL;
    /* free(NULL) is valid. Freeing the same allocation twice is undefined behavior. */
    free(values);
    return EXIT_SUCCESS;
}
