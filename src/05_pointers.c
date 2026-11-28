#include <stdio.h>

/* Адреса передаются по значению; разыменование * меняет исходные int. Оба указателя должны быть действительны. */
static void swap(int *left, int *right)
{
    int temporary = *left;
    *left = *right;
    *right = temporary;
}

/* int ** позволяет менять указатель вызывающей стороны, а не только число по его адресу. */
static void redirect(int **slot, int *target)
{
    *slot = target;
}

int main(void)
{
    int a = 10;
    int b = 20;
    int *p = &a;
    /* const int *: нельзя менять число через view, но сам указатель можно переназначать. */
    const int *view = p;
    /* int *const: нельзя переназначить указатель, но число по адресу менять можно. */
    int *const fixed = &b;
    swap(&a, &b);
    printf("a=%d, b=%d, view=%d\n", a, b, *view);
    *fixed = 30;
    redirect(&p, &b);
    printf("redirected=%d\n", *p);
    /* В C указатель на объект преобразуется в void * и обратно без явного приведения; разыменовывать void * нельзя. */
    void *generic = p;
    int *restored = generic;
    printf("restored=%d\n", *restored);
    /* NULL — нулевой указатель, не Python None; разыменование вызовет UB, а не исключение. */
    p = NULL;
    printf("null=%d\n", p == NULL);
    return 0;
}
