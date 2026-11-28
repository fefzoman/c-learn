#include "intvec.h"
/* SIZE_MAX — предел size_t, а не объём доступной памяти. */
#include <stdint.h>
#include <stdlib.h>

bool intvec_push(IntVec *v, int value)
{
    if (v->len == v->cap) {
        /* В C переполнение размера может дать слишком маленький блок; проверяем до умножения. */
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
        /* При отказе realloc старый блок жив; временный указатель сохраняет владельца. realloc(NULL, n) работает как malloc(n). */
        int *temporary = realloc(v->data, capacity * sizeof *v->data);
        if (temporary == NULL) {
            return false;
        }
        /* Успешный realloc делает старые указатели на блок и его элементы недействительными. */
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
    /* Составной литерал задаёт нулевые значения полей, включая нулевой указатель; это не требование нулевых битов памяти. */
    *v = (IntVec){0};
}
