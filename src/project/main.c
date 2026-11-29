#include "intvec.h"
#include "parse.h"
#include <stdio.h>
#include <stdlib.h>

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    /* Unlike subtraction of Python integers, a - b here could overflow and cause undefined behavior. */
    return (a > b) - (a < b);
}

/* The program borrows the argv strings; it must not free them. */
int main(int argc, char **argv)
{
    /* {0} initializes members by type, including null pointers. IntVec assignment would make only a shallow copy. */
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
    /* The pointer carries neither element count nor element size; pass both to the library explicitly. */
    qsort(values.data, values.len, sizeof values.data[0], compare_ints);
    if (printf("count=%zu min=%d max=%d\n", values.len, values.data[0], values.data[values.len - 1]) < 0) {
        goto cleanup;
    }
    for (size_t i = 0; i < values.len; ++i) {
        if (printf("%d%s", values.data[i], i + 1 == values.len ? "\n" : " ") < 0) {
            goto cleanup;
        }
    }
    /* An output error can surface when the buffer is flushed. It does not raise an exception. */
    if (fflush(stdout) == EOF) {
        goto cleanup;
    }
    status = EXIT_SUCCESS;
/* Release memory explicitly on every path. C has no garbage collection or Python with here. */
cleanup:
    intvec_destroy(&values);
    return status;
}
