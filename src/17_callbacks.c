#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* qsort передаёт адреса элементов без сведений об их типе; здесь они действительно указывают на int. */
static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    /* a - b могло бы переполнить int; результаты сравнений всегда дают безопасные -1, 0, 1. */
    return (a > b) - (a < b);
}

/* Контракт: count доступных элементов, диапазоны не перекрываются. restrict — обещание компилятору, не проверка. */
static void copy_ints(int *restrict destination, const int *restrict source, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}

int main(void)
{
    int source[] = {3, -1, 2};
    int sorted[3];
    size_t count = sizeof source / sizeof source[0];
    copy_ints(sorted, source, count);
    /* Указатель на функцию не хранит окружение замыкания; тип аргументов и результата должен совпадать. */
    int (*compare)(const void *, const void *) = compare_ints;
    /* Библиотеке явно передаются длина и размер элемента: указатель на массив этих сведений не несёт. */
    qsort(sorted, count, sizeof sorted[0], compare);
    for (size_t i = 0; i < count; ++i) {
        printf("%d%s", sorted[i], i + 1 == count ? "\n" : " ");
    }
    return 0;
}
