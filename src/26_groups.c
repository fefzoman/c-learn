#include <stdio.h>
#include <stdlib.h>

enum { MAX_DEPTH = 32 };

static const char *group(const char *text, size_t *at, unsigned depth,
                         size_t *count)
{
    if (depth > MAX_DEPTH) {
        return "nesting limit";
    }
    if (text[*at] != '[') {
        return "expected '['";
    }
    ++*at;
    for (;;) {
        switch (text[*at]) {
        case '[': {
            const char *error = group(text, at, depth + 1, count);
            if (error != NULL) {
                return error;
            }
            break;
        }
        case 'x':
            ++*at;
            break;
        case ']':
            ++*at;
            ++*count;
            return NULL;
        case '\0':
            return "expected ']'";
        default:
            return "invalid character";
        }
    }
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fputs("usage: 26_groups GROUP\n", stderr);
        return EXIT_FAILURE;
    }

    size_t at = 0, count = 0;
    const char *error = group(argv[1], &at, 1, &count);
    if (error == NULL && argv[1][at] != '\0') {
        error = "trailing input";
    }
    if (error != NULL) {
        fprintf(stderr, "byte %zu: %s\n", at, error);
        return EXIT_FAILURE;
    }
    return printf("groups=%zu\n", count) < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
