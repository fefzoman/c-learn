#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int status = EXIT_FAILURE;
    /* Close a FILE * explicitly with fclose. C has no equivalent of Python's automatic with cleanup here. */
    FILE *stream = tmpfile();
    if (stream == NULL) {
        fputs("tmpfile failed\n", stderr);
        return status;
    }
    if (fputs("10\n20\n", stream) == EOF || fflush(stream) == EOF) {
        fputs("write failed\n", stderr);
        goto cleanup;
    }
    /* An update stream has rules for switching between writing and reading; fseek handles the switch here. */
    if (fseek(stream, 0L, SEEK_SET) != 0) {
        fputs("seek failed\n", stderr);
        goto cleanup;
    }
    /* fgetc returns int to distinguish unsigned char values from EOF. A char can lose that distinction. */
    int ch;
    size_t lines = 0;
    /* EOF is reported by a read attempt. Do not use while (!feof(...)) to drive a read loop. */
    while ((ch = fgetc(stream)) != EOF) {
        if (ch == '\n') {
            ++lines;
        }
    }
    /* EOF can mean either end of file or a read error; ferror distinguishes them. No exception is raised. */
    if (ferror(stream)) {
        fputs("read failed\n", stderr);
        goto cleanup;
    }
    printf("lines=%zu, eof=%d\n", lines, feof(stream) != 0);
    status = EXIT_SUCCESS;
/* An explicit jump leads to cleanup; there is no exception-driven stack unwinding. */
cleanup:
    /* Closing can report a flush error. Do not use the FILE * after closing it. */
    if (fclose(stream) == EOF) {
        fputs("close failed\n", stderr);
        status = EXIT_FAILURE;
    }
    return status;
}
