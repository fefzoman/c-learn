/* Собственный заголовок позволяет компилятору сверить определения с общими объявлениями. */
#include "counter.h"

/* Одно определение объекта с внешним связыванием; не размещаем его в общем заголовке. */
unsigned int counter_calls = 0U;
/* На уровне файла static скрывает связывание имени; память существует всё выполнение программы. */
static unsigned int current = 0U;

unsigned int counter_next(void)
{
    ++counter_calls;
    current += counter_step();
    return current;
}
