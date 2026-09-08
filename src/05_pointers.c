#include <stdio.h>

static void swap(int *left, int *right)
{
    int temporary = *left;
    *left = *right;
    *right = temporary;
}

static void redirect(int **slot, int *target)
{
    *slot = target;
}

int main(void)
{
    int a = 10;
    int b = 20;
    int *p = &a;
    const int *view = p;
    int *const fixed = &b;
    swap(&a, &b);
    printf("a=%d, b=%d, view=%d\n", a, b, *view);
    *fixed = 30;
    redirect(&p, &b);
    printf("redirected=%d\n", *p);
    void *generic = p;
    int *restored = generic;
    printf("restored=%d\n", *restored);
    p = NULL;
    printf("null=%d\n", p == NULL);
    return 0;
}
