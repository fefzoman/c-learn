#include <stddef.h>
#include <stdio.h>

/* Alignment can require padding between members and at the end. sizeof includes it. */
struct Record {
    char tag;
    int count;
    short code;
};

enum Kind { INTEGER, REAL };
struct Value {
    enum Kind kind;
    /* Union members share storage. C does not enforce that the active member matches kind. */
    union {
        int integer;
        double real;
    } as;
};

int main(void)
{
    struct Record a = {.tag = 'A', .count = 42, .code = 7};
    /* Struct assignment copies the value. A pointer member is copied, but the pointed-to object is not. */
    struct Record b = a;
    b.count = 99;
    printf("original=%d, copy=%d\n", a.count, b.count);
    /* _Alignof gives the required alignment in bytes, not the object size. */
    printf("size=%zu, alignment=%zu\n", sizeof a, _Alignof(struct Record));
    /* offsetof from stddef.h gives a member's offset. Layout depends on the ABI; it does not define a portable file format. */
    printf("offsets: tag=%zu count=%zu code=%zu\n", offsetof(struct Record, tag),
           offsetof(struct Record, count), offsetof(struct Record, code));
    struct Value value = {.kind = REAL, .as.real = 1.5};
    switch (value.kind) {
    case INTEGER:
        printf("integer=%d\n", value.as.integer);
        break;
    case REAL:
        printf("real=%.1f\n", value.as.real);
        break;
    }
    return 0;
}
