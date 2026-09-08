#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int count = 3;
    for (int i = 0; i < count; ++i) {
        printf("step=%d\n", i);
    }
    printf("sizeof(int)=%zu, C version=%ld\n", sizeof(int), __STDC_VERSION__);
    return EXIT_SUCCESS;
}
