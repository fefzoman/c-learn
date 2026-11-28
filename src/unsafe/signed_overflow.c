/* НАМЕРЕННОЕ UB. Запуск только по lessons/15-debugging.md; сборка: make ub. */
/* INT_MAX — макрос верхней границы int на целевой платформе. */
#include <limits.h>

int main(void)
{
    /* volatile не делает переполнение допустимым; здесь сохраняет наблюдаемое чтение для опыта. */
    volatile int maximum = INT_MAX;
    /* C int не расширяется как Python int: непредставимая знаковая сумма вызывает UB. */
    return maximum + 1;
}
