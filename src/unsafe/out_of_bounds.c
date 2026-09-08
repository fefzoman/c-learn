/* INTENTIONAL UNDEFINED BEHAVIOR. See lessons/15-debugging.md. */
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
    int result = values[argc + 1]; /* Default argc=1: reads values[2]. */
    free(values);
    return result;
}
