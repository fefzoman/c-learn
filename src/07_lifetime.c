#include <stdio.h>

static unsigned int next_id(void)
{
    static unsigned int counter; /* Static storage: initialized to zero. */
    return ++counter;
}

static void visit(unsigned int depth)
{
    unsigned int local = depth;
    printf("enter depth=%u address=%p\n", depth, (void *)&local);
    if (depth > 0U) {
        visit(depth - 1U);
    }
    printf("leave depth=%u value=%u\n", depth, local);
}

int main(void)
{
    unsigned int first = next_id();
    unsigned int second = next_id();
    printf("ids=%u,%u\n", first, second);
    visit(2U);
    return 0;
}
