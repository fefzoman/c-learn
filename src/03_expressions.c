#include <stdbool.h>
#include <stdio.h>

static bool nonzero(int value)
{
    printf("checked=%d\n", value);
    return value != 0;
}

/* int передаётся по значению: меняется копия; удвоенное значение должно помещаться в int. */
static int doubled(int value)
{
    value *= 2;
    return value;
}

int main(void)
{
    int x = 7;
    int copy = doubled(x);
    printf("x=%d, returned=%d\n", x, copy);
    if (nonzero(0) && nonzero(9)) {
        puts("both nonzero");
    }
    int total = 0;
    for (int i = 0; i < 5; ++i) {
        if (i == 2) {
            continue;
        }
        total += i;
    }
    switch (total) {
    case 8:
        puts("total=8");
        break;
    default:
        puts("unexpected total");
        break;
    }
    /*
     * Оба изменения x вынесены в отдельные выражения. В C порядок аргументов
     * функции не задан; вызов f(x++, ++x) привёл бы к неопределённому поведению.
     */
    int before = x++;
    int after = ++x;
    printf("before=%d, after=%d, x=%d\n", before, after, x);
    return 0;
}
