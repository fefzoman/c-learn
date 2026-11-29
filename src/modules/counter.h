/* The guard applies within one translation unit. It does not act like Python's one-time import. */
#ifndef C_LEARN_COUNTER_H
#define C_LEARN_COUNTER_H

#define COUNTER_STEP 1U
/* extern declares the shared object without defining it here. Its definition is in counter.c. */
extern unsigned int counter_calls;
unsigned int counter_next(void);

/* static allows a separate definition in each translation unit. inline does not require call substitution. */
static inline unsigned int counter_step(void)
{
    return COUNTER_STEP;
}

#endif
