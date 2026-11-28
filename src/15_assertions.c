#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* _Static_assert проверяется при компиляции; assert — во время выполнения и отключается макросом NDEBUG. */
_Static_assert(sizeof(char) == 1, "C byte is sizeof(char)");

/* Указатель не проверяет длину: вызывающая сторона обязана предоставить count живых элементов и выходной int. */
static bool find_max(const int *values, size_t count, int *out)
{
    if (values == NULL || count == 0 || out == NULL) {
        return false;
    }
    int best = values[0];
    for (size_t i = 1; i < count; ++i) {
        if (values[i] > best) {
            best = values[i];
        }
    }
    *out = best;
    return true;
}

int main(void)
{
    int values[] = {-4, -2, -9};
    int result = 0;
    /* Обязательную работу не помещают внутрь assert: при NDEBUG выражение вообще не вычисляется. */
    bool found = find_max(values, sizeof values / sizeof values[0], &result);
    assert(found && result == -2);
    if (!found || result != -2) {
        return 1;
    }
    bool empty = find_max(NULL, 0, &result);
    assert(!empty);
    printf("max=%d empty accepted=%d\n", result, empty);
    return empty ? 1 : 0;
}
