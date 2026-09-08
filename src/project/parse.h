#ifndef C_LEARN_PARSE_H
#define C_LEARN_PARSE_H

#include <stdbool.h>

/* Borrowed NUL-terminated input; optional surrounding whitespace, base 10.
 * text and out must be non-NULL. Failure leaves *out unchanged. */
bool parse_int(const char *text, int *out);

#endif
