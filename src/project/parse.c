#include "parse.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

bool parse_int(const char *text, int *out)
{
    char *end;
    /* strtol не бросает исключения; errno нужно сбросить, поскольку успешный вызов не обязан его обнулять. */
    errno = 0;
    /* strtol записывает через char ** адрес первого непрочитанного символа; возвращаемый long может быть шире int. */
    long value = strtol(text, &end, 10);
    /* ERANGE сообщает выход за диапазон long; границы int проверяются отдельно, до сужающего приведения. */
    if (end == text || errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return false;
    }
    /* ctype-функции требуют EOF либо значение unsigned char; отрицательный обычный char недопустим. */
    while (isspace((unsigned char)*end)) {
        ++end;
    }
    if (*end != '\0') {
        return false;
    }
    /* Приведение C само не проверяет диапазон и не бросает исключения; корректность обеспечена проверками выше. */
    *out = (int)value;
    return true;
}
