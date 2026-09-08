/* INTENTIONAL UNDEFINED BEHAVIOR. See lessons/15-debugging.md. */
#include <stdlib.h>

int main(void)
{
    int *owner = malloc(sizeof *owner);
    if (owner == NULL) {
        return 1;
    }
    *owner = 42;
    int *alias = owner;
    free(owner);
    owner = NULL;
    return *alias; /* The assignment to owner did not repair alias. */
}
