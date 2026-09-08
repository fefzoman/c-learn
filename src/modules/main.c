#include "counter.h"
#include "counter.h" /* Deliberate: the header guard prevents repeated definitions. */
#include <stdio.h>

int main(void)
{
    unsigned int first = counter_next();
    unsigned int second = counter_next();
    printf("ids=%u,%u calls=%u\n", first, second, counter_calls);
    return 0;
}
