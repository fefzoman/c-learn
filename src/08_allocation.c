/* SIZE_MAX — максимум size_t, а не объём свободной памяти. size_t — беззнаковый тип размеров. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count = 3;
    int *values = NULL;
    /* Беззнаковое произведение может закольцеваться. sizeof *values не разыменовывает NULL. */
    if (count > SIZE_MAX / sizeof *values) {
        return EXIT_FAILURE;
    }
    /* malloc возвращает неинициализированную память либо NULL; в C приведение void * к int * не требуется. */
    values = malloc(count * sizeof *values);
    if (values == NULL) {
        fputs("allocation failed\n", stderr);
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < count; ++i) {
        values[i] = (int)i + 1;
    }
    size_t larger = 6;
    if (larger > SIZE_MAX / sizeof *values) {
        free(values);
        return EXIT_FAILURE;
    }
    /*
     * При отказе realloc старый блок остаётся жив: прямое values = realloc(...) потеряло бы его адрес.
     * При успехе старые указатели недействительны, даже если численный адрес не изменился.
     */
    int *temporary = realloc(values, larger * sizeof *values);
    if (temporary == NULL) {
        free(values);
        return EXIT_FAILURE;
    }
    values = temporary;
    /* Добавленная realloc память не инициализируется автоматически. */
    for (size_t i = count; i < larger; ++i) {
        values[i] = 0;
    }
    printf("first=%d, last=%d, count=%zu\n", values[0], values[larger - 1], larger);
    /* free завершает время жизни блока. Присваивание NULL не исправляет другие копии старого указателя. */
    free(values);
    values = NULL;
    /* free(NULL) разрешён; повторный free того же ненулевого адреса — UB. */
    free(values);
    return EXIT_SUCCESS;
}
