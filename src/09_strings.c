#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    /* Свой изменяемый массив: три символа и завершающий NUL, всего четыре байта. */
    char word[] = "cat";
    /* Указатель на литерал: менять сам литерал нельзя, несмотря на отсутствие const у его массива в C. */
    const char *literal = "cat";
    word[0] = 'b';
    /* strlen ищет NUL и считает байты; sizeof массива даёт ёмкость. Указатель сам этих размеров не хранит. */
    printf("word=%s, literal=%s, length=%zu, capacity=%zu\n", word, literal, strlen(word), sizeof word);
    char output[16];
    /* Возврат snprintf — требуемая длина без NUL либо отрицательная ошибка; переполнение буфера не даёт исключения. */
    int written = snprintf(output, sizeof output, "%s:%d", word, 42);
    if (written < 0 || (size_t)written >= sizeof output) {
        fputs("formatting failed or output truncated\n", stderr);
        return EXIT_FAILURE;
    }
    puts(output);
    /* В C17 u8 задаёт UTF-8 в char[]. strlen посчитает 12 байтов, не 6 кодовых точек, как len(str) в Python. */
    const char utf8[] = u8"Привет";
    printf("UTF-8 bytes=%zu\n", strlen(utf8));
    char shifted[] = "abcd";
    /* memmove разрешает перекрытие диапазонов, memcpy — нет. Завершающий NUL здесь не сдвигается. */
    memmove(shifted + 1, shifted, 3);
    printf("overlap=%s\n", shifted);
    /* ctype-функциям допустимы EOF или значения unsigned char; обычный char может быть отрицательным. */
    printf("upper=%c\n", toupper((unsigned char)word[0]));
    return EXIT_SUCCESS;
}
