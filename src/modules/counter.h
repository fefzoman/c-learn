/* Защита заголовка действует внутри одной единицы трансляции, не как однократное выполнение Python import. */
#ifndef C_LEARN_COUNTER_H
#define C_LEARN_COUNTER_H

#define COUNTER_STEP 1U
/* extern объявляет общий объект без выделения здесь нового; определение находится в counter.c. */
extern unsigned int counter_calls;
unsigned int counter_next(void);

/* static позволяет иметь отдельное определение в каждой единице; inline не обязывает компилятор встраивать вызов. */
static inline unsigned int counter_step(void)
{
    return COUNTER_STEP;
}

#endif
