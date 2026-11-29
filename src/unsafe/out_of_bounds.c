/* Intentional undefined behavior. Build with make ub and run only as described in lessons/15-debugging.md. */
#include <stdlib.h>

int main(int argc, char **argv)
{
    (void)argv;
    int *values = malloc(2 * sizeof *values);
    if (values == NULL) {
        return 1;
    }
    values[0] = 10;
    values[1] = 20;
    /* With the usual argc of 1, values[2] is outside the allocation. C does not check the index or raise IndexError. */
    int result = values[argc + 1];
    free(values);
    return result;
}
