/* НАМЕРЕННОЕ UB. Запуск только по lessons/15-debugging.md; сборка: make ub. */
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
    /* При обычном argc=1 читается values[2] за блоком. C не проверит индекс и не выдаст Python IndexError. */
    int result = values[argc + 1];
    free(values);
    return result;
}
