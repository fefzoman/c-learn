#include "counter.h"

unsigned int counter_calls = 0U;
static unsigned int current = 0U;

unsigned int counter_next(void)
{
    ++counter_calls;
    current += counter_step();
    return current;
}
