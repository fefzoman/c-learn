#include <stdio.h>

/* static on a function gives it internal linkage; it does not affect the lifetime of its parameters. */
static unsigned int next_id(void)
{
    /* A local static object lives for the entire execution and is zero-initialized once. */
    static unsigned int counter;
    return ++counter;
}

static void visit(unsigned int depth)
{
    /* Each call gets its own automatic object. Taking its address does not extend its lifetime past the return. */
    unsigned int local = depth;
    printf("enter depth=%u address=%p\n", depth, (void *)&local);
    if (depth > 0U) {
        visit(depth - 1U);
    }
    printf("leave depth=%u value=%u\n", depth, local);
}

int main(void)
{
    /* Separate calls establish the order. C does not specify evaluation order among printf arguments. */
    unsigned int first = next_id();
    unsigned int second = next_id();
    printf("ids=%u,%u\n", first, second);
    visit(2U);
    return 0;
}
