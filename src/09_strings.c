#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char word[] = "cat";
    const char *literal = "cat";
    word[0] = 'b';
    printf("word=%s, literal=%s, length=%zu, capacity=%zu\n", word, literal, strlen(word), sizeof word);
    char output[16];
    int written = snprintf(output, sizeof output, "%s:%d", word, 42);
    if (written < 0 || (size_t)written >= sizeof output) {
        fputs("formatting failed or output truncated\n", stderr);
        return EXIT_FAILURE;
    }
    puts(output);
    const char utf8[] = u8"Привет";
    printf("UTF-8 bytes=%zu\n", strlen(utf8));
    char shifted[] = "abcd";
    memmove(shifted + 1, shifted, 3);
    printf("overlap=%s\n", shifted);
    printf("upper=%c\n", toupper((unsigned char)word[0]));
    return EXIT_SUCCESS;
}
