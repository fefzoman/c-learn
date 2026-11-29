/* The guard makes repeated inclusion safe. The linker resolves counter_next from another object file. */
#include "counter.h"
#include "counter.h"
#include <stdio.h>

int main(void)
{
    /* Separate calls establish the order. C does not specify the evaluation order of printf arguments. */
    unsigned int first = counter_next();
    unsigned int second = counter_next();
    printf("ids=%u,%u calls=%u\n", first, second, counter_calls);
    return 0;
}
