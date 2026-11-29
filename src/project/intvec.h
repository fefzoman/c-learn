/* The guard prevents repeated inclusion within a translation unit. */
#ifndef C_LEARN_INTVEC_H
#define C_LEARN_INTVEC_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Owns data. Initialize with {0} and release with intvec_destroy.
 * Invariants: len <= cap; cap == 0 if and only if data == NULL.
 * Elements in [0, len) are initialized. Copying the struct does not copy the allocation;
 * do not create two owners or keep pointers into the block across growth.
 */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} IntVec;

/* v must be a non-null pointer to a valid IntVec. On failure, the previous state is unchanged. */
bool intvec_push(IntVec *v, int value);

/* v must be valid. The call resets it to empty, so it is safe to call again. */
void intvec_destroy(IntVec *v);

#endif
