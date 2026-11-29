#include <stdio.h>

/* Pointers are passed by value, but dereferencing them lets you change the original ints. Both must be valid. */
static void swap(int *left, int *right)
{
    int temporary = *left;
    *left = *right;
    *right = temporary;
}

/* int ** lets you change the caller's pointer, not just the value it points to. */
static void redirect(int **slot, int *target)
{
    *slot = target;
}

int main(void)
{
    int a = 10;
    int b = 20;
    int *p = &a;
    /* const int *: you can reassign view but cannot use it to change the integer. */
    const int *view = p;
    /* int *const: you cannot reassign the pointer but can change the integer it points to. */
    int *const fixed = &b;
    swap(&a, &b);
    printf("a=%d, b=%d, view=%d\n", a, b, *view);
    *fixed = 30;
    redirect(&p, &b);
    printf("redirected=%d\n", *p);
    /* Object pointers convert to void * and back without casts. You cannot dereference void *. */
    void *generic = p;
    int *restored = generic;
    printf("restored=%d\n", *restored);
    /* NULL is a null pointer, not Python None. Dereferencing it is undefined behavior. */
    p = NULL;
    printf("null=%d\n", p == NULL);
    return 0;
}
