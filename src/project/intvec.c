#include "intvec.h"
#include <stdint.h>
#include <stdlib.h>

bool intvec_push(IntVec *v, int value)
{
    if (v->len == v->cap) {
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
        int *temporary = realloc(v->data, capacity * sizeof *v->data);
        if (temporary == NULL) {
            return false;
        }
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
    *v = (IntVec){0};
}
