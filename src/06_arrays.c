#include <stddef.h>
#include <stdio.h>

/* Указатель не хранит длину; count передаётся отдельно. Элементы доступны, промежуточные суммы помещаются в int. */
static int sum(const int *values, size_t count)
{
    int result = 0;
    for (size_t i = 0; i < count; ++i) {
        result += values[i];
    }
    return result;
}

int main(void)
{
    int values[] = {10, 20, 30};
    /* Работает только для настоящего массива; sizeof указателя не даёт длину последовательности. */
    size_t count = sizeof values / sizeof values[0];
    /* Преобразование массива в указатель (array decay): здесь теряется информация о длине. */
    int *element = values;
    /* &values — указатель на весь массив; его шаг равен трём int, а не одному. */
    int (*whole)[3] = &values;
    printf("count=%zu, array bytes=%zu, pointer bytes=%zu\n", count, sizeof values, sizeof element);
    printf("element stride=%zu, array stride=%zu\n", sizeof *element, sizeof *whole);
    /* Границу за массивом можно получить, но нельзя разыменовывать. Разность имеет тип ptrdiff_t (%td). */
    printf("sum=%d, distance=%td\n", sum(values, count), (values + count) - values);
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};
    /* Двумерный массив преобразуется в указатель на строку, не в int **. */
    int (*row)[3] = matrix;
    printf("matrix[1][2]=%d, row bytes=%zu\n", row[1][2], sizeof *row);
    return 0;
}
