/* Защита от повторной обработки заголовка в одной единице трансляции. */
#ifndef C_LEARN_INTVEC_H
#define C_LEARN_INTVEC_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Владеет data: инициализация через {0}, освобождение через intvec_destroy.
 * Инварианты: len <= cap; cap == 0 тогда и только тогда, когда data == NULL.
 * Элементы [0, len) инициализированы. Копирование структуры не клонирует блок;
 * две владеющие копии недопустимы. Указатели на элементы не сохраняют через рост.
 */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} IntVec;

/* v — ненулевой указатель на корректный IntVec. При отказе прежнее состояние сохраняется. */
bool intvec_push(IntVec *v, int value);

/* v должен быть действителен; возвращает пустое состояние, поэтому повторный destroy разрешён. */
void intvec_destroy(IntVec *v);

#endif
