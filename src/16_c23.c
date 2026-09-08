#include <stdio.h>

#if __STDC_VERSION__ < 202311L
#error "Build this file in C23 mode"
#endif

static_assert(sizeof(char) == 1);

int main(void)
{
    bool enabled = true;
    int *pointer = nullptr;
    unsigned int mask = 0b1010'0001U;
    typeof(mask) copy = mask;
    printf("enabled=%d null=%d mask=%u\n", enabled, pointer == nullptr, copy);
    return 0;
}
