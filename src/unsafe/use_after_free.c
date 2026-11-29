/* Intentional undefined behavior. Build with make ub and run only as described in lessons/15-debugging.md. */
#include <stdlib.h>

int main(void)
{
    int *owner = malloc(sizeof *owner);
    if (owner == NULL) {
        return 1;
    }
    *owner = 42;
    /* Copying a pointer does not keep the pointed-to object alive, unlike an owning reference in Python. */
    int *alias = owner;
    free(owner);
    /* Only owner is changed. alias remains invalid after free. */
    owner = NULL;
    /* Dereferencing after free causes undefined behavior even if the old bytes are still visible in memory. */
    return *alias;
}
