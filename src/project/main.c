#include "intvec.h"
#include "parse.h"
#include <stdio.h>
#include <stdlib.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    /* В отличие от Python int, a - b могло бы переполниться и вызвать UB. */
    return (a > b) - (a < b);
}

/* argv — заимствованные строки среды; программа не должна освобождать их через free. */
int main(int argc, char **argv)
{
    /* {0} инициализирует поля по их типам, включая NULL. Обычное присваивание IntVec создало бы лишь поверхностную копию. */
    IntVec values = {0};
    int status = EXIT_FAILURE;
    if (argc < 2) {
        fputs("usage: 18_numbers INTEGER...\n", stderr);
        goto cleanup;
    }
    for (int i = 1; i < argc; ++i) {
        int value;
        if (!parse_int(argv[i], &value)) {
            fprintf(stderr, "invalid integer: %s\n", argv[i]);
            goto cleanup;
        }
        if (!intvec_push(&values, value)) {
            fputs("cannot grow vector\n", stderr);
            goto cleanup;
        }
    }
    /* Указатель не несёт длину и размер элементов: они передаются библиотеке явно. */
    qsort(values.data, values.len, sizeof values.data[0], compare_ints);
    if (printf("count=%zu min=%d max=%d\n", values.len, values.data[0], values.data[values.len - 1]) < 0) {
        goto cleanup;
    }
    for (size_t i = 0; i < values.len; ++i) {
        if (printf("%d%s", values.data[i], i + 1 == values.len ? "\n" : " ") < 0) {
            goto cleanup;
        }
    }
    /* Ошибка вывода может проявиться при сбросе буфера и не создаёт автоматического исключения. */
    if (fflush(stdout) == EOF) {
        goto cleanup;
    }
    status = EXIT_SUCCESS;
/* Память освобождается явно на всех путях; автоматической сборки мусора и выхода через with нет. */
cleanup:
    intvec_destroy(&values);
    return status;
}
