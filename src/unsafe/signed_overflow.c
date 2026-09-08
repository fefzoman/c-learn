/* INTENTIONAL UNDEFINED BEHAVIOR. See lessons/15-debugging.md. */
#include <limits.h>

int main(void)
{
    volatile int maximum = INT_MAX;
    return maximum + 1;
}
