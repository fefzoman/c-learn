/* Including the module's own header lets the compiler check its definitions against the declarations. */
#include "counter.h"

/* Define the object with external linkage once, not in the shared header. */
unsigned int counter_calls = 0U;
/* File-scope static gives the name internal linkage; the object lives for the entire execution. */
static unsigned int current = 0U;

unsigned int counter_next(void)
{
    ++counter_calls;
    current += counter_step();
    return current;
}
