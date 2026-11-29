#include "parse.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

bool parse_int(const char *text, int *out)
{
    char *end;
    /* strtol does not throw exceptions. Clear errno because success need not reset it. */
    errno = 0;
    /* strtol stores the address of the first unread character through char **. long can be wider than int. */
    long value = strtol(text, &end, 10);
    /* ERANGE signals a result outside the long range. Check the int bounds separately before narrowing. */
    if (end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    /* ctype functions accept EOF or values representable as unsigned char, not negative plain char values. */
    while (isspace((unsigned char)*end)) {
        ++end;
    }
    if (*end != '\0') {
        return false;
    }
    /* The cast does not check the range or throw an exception; the checks above ensure the value fits. */
    *out = (int)value;
    return true;
}
