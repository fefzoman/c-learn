#include <limits.h>
/* Заголовок C23: ckd_add/ckd_sub/ckd_mul сообщают переполнение без UB обычной знаковой арифметики. */
#include <stdckdint.h>
#include <stdio.h>

int main(void)
{
    int result = 0;
    /* Диапазон определяется типом *(&result), то есть int. true означает переполнение, а не успех. */
    if (ckd_add(&result, INT_MAX, 1)) {
        puts("overflow detected");
    } else {
        return 1;
    }
    /* Результат записывается через указатель; после отказа его нельзя считать точным математическим ответом. */
    if (ckd_mul(&result, 6, 7)) {
        return 1;
    }
    printf("product=%d\n", result);
    return 0;
}
