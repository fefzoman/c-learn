#include <stdio.h>
#include <stdlib.h>

/* main returns the process exit status. void declares that it takes no parameters. */
int main(void)
{
    int count = 3;
    for (int i = 0; i < count; ++i) {
        printf("step=%d\n", i);
    }
    /*
     * sizeof returns the size in bytes as size_t; use %zu to print it.
     * __STDC_VERSION__ is a language version macro: in C17 it is the long value 201710L (%ld).
     * Unlike in Python, passing the wrong argument type for a printf format can cause undefined behavior.
     */
    printf("sizeof(int)=%zu, C version=%ld\n", sizeof(int), __STDC_VERSION__);
    return EXIT_SUCCESS;
}
