#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int status = EXIT_FAILURE;
    FILE *stream = tmpfile();
    if (stream == NULL) {
        fputs("tmpfile failed\n", stderr);
        return status;
    }
    if (fputs("10\n20\n", stream) == EOF || fflush(stream) == EOF) {
        fputs("write failed\n", stderr);
        goto cleanup;
    }
    if (fseek(stream, 0L, SEEK_SET) != 0) {
        fputs("seek failed\n", stderr);
        goto cleanup;
    }
    int ch;
    size_t lines = 0;
    while ((ch = fgetc(stream)) != EOF) {
        if (ch == '\n') {
            ++lines;
        }
    }
    if (ferror(stream)) {
        fputs("read failed\n", stderr);
        goto cleanup;
    }
    printf("lines=%zu, eof=%d\n", lines, feof(stream) != 0);
    status = EXIT_SUCCESS;
cleanup:
    if (fclose(stream) == EOF) {
        fputs("close failed\n", stderr);
        status = EXIT_FAILURE;
    }
    return status;
}
