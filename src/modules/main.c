/* Повторное включение безопасно благодаря защите заголовка; тело counter_next подключит компоновщик из другого .o. */
#include "counter.h"
#include "counter.h"
#include <stdio.h>

int main(void)
{
    /* Раздельные инструкции задают порядок вызовов; порядок аргументов одного printf в C не определён. */
    unsigned int first = counter_next();
    unsigned int second = counter_next();
    printf("ids=%u,%u calls=%u\n", first, second, counter_calls);
    return 0;
}
