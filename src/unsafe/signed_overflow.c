/* Intentional undefined behavior. Build with make ub and run only as described in lessons/15-debugging.md. */
/* INT_MAX is the maximum int value on the target platform. */
#include <limits.h>

int main(void)
{
    /* volatile makes the read observable for the experiment; it does not make overflow valid. */
    volatile int maximum = INT_MAX;
    /* C int does not grow like Python int. A signed sum outside its range causes undefined behavior. */
    return maximum + 1;
}
