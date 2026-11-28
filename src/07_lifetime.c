#include <stdio.h>

/* static перед функцией — внутреннее связывание, а не время жизни её параметров. */
static unsigned int next_id(void)
{
    /* Локальный static живёт всё выполнение и автоматически инициализируется нулём один раз. */
    static unsigned int counter;
    return ++counter;
}

static void visit(unsigned int depth)
{
    /* У каждого вызова свой автоматический объект; его адрес не продлевает время жизни после возврата. */
    unsigned int local = depth;
    printf("enter depth=%u address=%p\n", depth, (void *)&local);
    if (depth > 0U) {
        visit(depth - 1U);
    }
    printf("leave depth=%u value=%u\n", depth, local);
}

int main(void)
{
    /* Раздельные вызовы задают порядок; в аргументах одного printf порядок вычисления C не гарантирует. */
    unsigned int first = next_id();
    unsigned int second = next_id();
    printf("ids=%u,%u\n", first, second);
    visit(2U);
    return 0;
}
