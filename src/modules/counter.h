#ifndef C_LEARN_COUNTER_H
#define C_LEARN_COUNTER_H

#define COUNTER_STEP 1U
extern unsigned int counter_calls;
unsigned int counter_next(void);

static inline unsigned int counter_step(void)
{
    return COUNTER_STEP;
}

#endif
