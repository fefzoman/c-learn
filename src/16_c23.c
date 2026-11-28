#include <stdio.h>

/* __STDC_VERSION__ — макрос версии языка; #if/#error проверяют режим при сборке, а не при запуске. */
#if __STDC_VERSION__ < 202311L
#error "Build this file in C23 mode"
#endif

/* В C23 это ключевое слово; сообщение можно опустить. sizeof(char)==1 не означает CHAR_BIT==8. */
static_assert(sizeof(char) == 1);

int main(void)
{
    /* В C23 bool/true доступны без stdbool.h; тип переменной остаётся статическим. */
    bool enabled = true;
    /* nullptr — константа нулевого указателя специального типа, а не объект Python None. */
    int *pointer = nullptr;
    /* U задаёт unsigned int; C23 использует апостроф как разделитель цифр. */
    unsigned int mask = 0b1010'0001U;
    /* typeof определяет тип при трансляции, не во время выполнения. Здесь это unsigned int. */
    typeof(mask) copy = mask;
    printf("enabled=%d null=%d mask=%u\n", enabled, pointer == nullptr, copy);
    return 0;
}
