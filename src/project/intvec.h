#ifndef C_LEARN_INTVEC_H
#define C_LEARN_INTVEC_H

#include <stdbool.h>
#include <stddef.h>

/* Owns data. Initialize with {0}. Do not copy an owning IntVec by assignment.
 * Invariant: len <= cap; cap == 0 iff data == NULL.
 * Elements [0, len) are initialized. No pointers into data survive growth. */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} IntVec;

/* v must point to an initialized valid vector. On failure v is unchanged. */
bool intvec_push(IntVec *v, int value);
/* Frees data and restores the empty invariant. v must be non-NULL. */
void intvec_destroy(IntVec *v);

#endif
