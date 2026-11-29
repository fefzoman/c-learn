#include "intvec.h"
/* SIZE_MAX is the limit of size_t, not the amount of available memory. */
#include <stdint.h>
#include <stdlib.h>

bool intvec_push(IntVec *v, int value)
{
    if (v->len == v->cap) {
        /* Size wraparound can produce too small an allocation, so check before multiplying. */
        const size_t maximum = SIZE_MAX / sizeof *v->data;
        if (v->cap >= maximum) {
            return false;
        }
        size_t capacity;
        if (v->cap == 0) {
            capacity = maximum < 4 ? maximum : 4;
        } else {
            capacity = v->cap > maximum / 2 ? maximum : v->cap * 2;
        }
        /* On realloc failure the old block survives. A temporary preserves its owner. realloc(NULL, n) acts like malloc(n). */
        int *temporary = realloc(v->data, capacity * sizeof *v->data);
        if (temporary == NULL) {
            return false;
        }
        /* Successful realloc invalidates old pointers to the block and its elements. */
        v->data = temporary;
        v->cap = capacity;
    }
    v->data[v->len] = value;
    ++v->len;
    return true;
}

void intvec_destroy(IntVec *v)
{
    free(v->data);
    /* The compound literal zero-initializes the members, including a null pointer, without requiring all-zero bits. */
    *v = (IntVec){0};
}
