#include "parse.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

bool parse_int(const char *text, int *out)
{
    char *end;
    errno = 0;
    long value = strtol(text, &end, 10);
    if (end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    while (isspace((unsigned char)*end)) {
        ++end;
    }
    if (*end != '\0') {
        return false;
    }
    *out = (int)value;
    return true;
}
