#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int status = EXIT_FAILURE;
    /* FILE * — библиотечный поток. Его нужно явно закрыть через fclose; аналога автоматического with здесь нет. */
    FILE *stream = tmpfile();
    if (stream == NULL) {
        fputs("tmpfile failed\n", stderr);
        return status;
    }
    if (fputs("10\n20\n", stream) == EOF || fflush(stream) == EOF) {
        fputs("write failed\n", stderr);
        goto cleanup;
    }
    /* Поток открыт для чтения и записи: переключение операций требует правил синхронизации; здесь помогает fseek. */
    if (fseek(stream, 0L, SEEK_SET) != 0) {
        fputs("seek failed\n", stderr);
        goto cleanup;
    }
    /* fgetc возвращает int, чтобы различать значения unsigned char и EOF; char может потерять это различие. */
    int ch;
    size_t lines = 0;
    /* EOF — результат попытки чтения, а не заранее известный конец; while (!feof(...)) неверен. */
    while ((ch = fgetc(stream)) != EOF) {
        if (ch == '\n') {
            ++lines;
        }
    }
    /* Возврат EOF объединяет конец файла и ошибку; ferror различает их. Автоматического исключения нет. */
    if (ferror(stream)) {
        fputs("read failed\n", stderr);
        goto cleanup;
    }
    printf("lines=%zu, eof=%d\n", lines, feof(stream) != 0);
    status = EXIT_SUCCESS;
/* Ресурс освобождается явным переходом, а не раскруткой стека при исключении. */
cleanup:
    /* Даже закрытие может сообщить об ошибке сброса буфера; FILE * после закрытия использовать нельзя. */
    if (fclose(stream) == EOF) {
        fputs("close failed\n", stderr);
        status = EXIT_FAILURE;
    }
    return status;
}
