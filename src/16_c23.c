#include <stdio.h>

/* __STDC_VERSION__ is the language version macro. #if and #error check the mode at build time. */
#if __STDC_VERSION__ < 202311L
#error "Build this file in C23 mode"
#endif

/* static_assert is a keyword in C23, and the message is optional. sizeof(char)==1 does not imply CHAR_BIT==8. */
static_assert(sizeof(char) == 1);

int main(void)
{
    /* C23 provides bool and true without stdbool.h. The variable still has a static type. */
    bool enabled = true;
    /* nullptr is a null pointer constant of its own type, not an object like Python None. */
    int *pointer = nullptr;
    /* U selects unsigned int; C23 permits an apostrophe as a digit separator. */
    unsigned int mask = 0b1010'0001U;
    /* typeof determines the type at compile time. Here it is unsigned int. */
    typeof(mask) copy = mask;
    printf("enabled=%d null=%d mask=%u\n", enabled, pointer == nullptr, copy);
    return 0;
}
