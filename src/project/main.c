#include "intvec.h"
#include "parse.h"
#include <stdio.h>
#include <stdlib.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

int main(int argc, char **argv)
{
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
    qsort(values.data, values.len, sizeof values.data[0], compare_ints);
    if (printf("count=%zu min=%d max=%d\n", values.len, values.data[0], values.data[values.len - 1]) < 0) {
        goto cleanup;
    }
    for (size_t i = 0; i < values.len; ++i) {
        if (printf("%d%s", values.data[i], i + 1 == values.len ? "\n" : " ") < 0) {
            goto cleanup;
        }
    }
    if (fflush(stdout) == EOF) {
        goto cleanup;
    }
    status = EXIT_SUCCESS;
cleanup:
    intvec_destroy(&values);
    return status;
}
