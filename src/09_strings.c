#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    /* This writable array holds three characters and a trailing NUL, four bytes in all. */
    char word[] = "cat";
    /* The pointer refers to a string literal. Do not modify the literal even though its array type lacks const. */
    const char *literal = "cat";
    word[0] = 'b';
    /* strlen counts bytes up to NUL; sizeof gives the array's capacity. A pointer carries neither size. */
    printf("word=%s, literal=%s, length=%zu, capacity=%zu\n", word, literal, strlen(word), sizeof word);
    char output[16];
    /* snprintf returns the required length excluding NUL, or a negative value on error. Truncation is not an exception. */
    int written = snprintf(output, sizeof output, "%s:%d", word, 42);
    if (written < 0 || (size_t)written >= sizeof output) {
        fputs("formatting failed or output truncated\n", stderr);
        return EXIT_FAILURE;
    }
    puts(output);
    /* In C17, u8 produces UTF-8 in char[]. strlen counts 12 bytes; Python len(str) would count 6 code points. */
    const char utf8[] = u8"Привет";
    printf("UTF-8 bytes=%zu\n", strlen(utf8));
    char shifted[] = "abcd";
    /* memmove allows overlap; memcpy does not. The trailing NUL is not moved here. */
    memmove(shifted + 1, shifted, 3);
    printf("overlap=%s\n", shifted);
    /* ctype functions accept EOF and values representable as unsigned char. Plain char can be negative. */
    printf("upper=%c\n", toupper((unsigned char)word[0]));
    return EXIT_SUCCESS;
}
