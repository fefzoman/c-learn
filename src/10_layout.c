#include <stddef.h>
#include <stdio.h>

/* Между полями и в конце структуры возможно заполнение для выравнивания; sizeof включает его. */
struct Record {
    char tag;
    int count;
    short code;
};

enum Kind { INTEGER, REAL };
struct Value {
    enum Kind kind;
    /* Поля union делят одну память; соответствие поля метке kind язык не проверяет. */
    union {
        int integer;
        double real;
    } as;
};

int main(void)
{
    struct Record a = {.tag = 'A', .count = 42, .code = 7};
    /* Структура копируется по значению. Поле-указатель копировалось бы как адрес без клонирования данных. */
    struct Record b = a;
    b.count = 99;
    printf("original=%d, copy=%d\n", a.count, b.count);
    /* _Alignof — требуемое выравнивание типа в байтах; это не размер объекта. */
    printf("size=%zu, alignment=%zu\n", sizeof a, _Alignof(struct Record));
    /* offsetof из stddef.h даёт смещение поля; расположение зависит от ABI и не задаёт переносимый формат файла. */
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
