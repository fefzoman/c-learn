/* The guard prevents repeated inclusion within a translation unit. */
#ifndef C_LEARN_PARSE_H
#define C_LEARN_PARSE_H

#include <stdbool.h>

/*
 * text is a borrowed NUL-terminated string; out points to a writable int. Neither may be NULL.
 * Whitespace is allowed around the decimal number. On failure, *out is unchanged.
 * The function neither owns the input string nor extends its lifetime.
 */
bool parse_int(const char *text, int *out);

#endif
