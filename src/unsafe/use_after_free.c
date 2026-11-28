/* НАМЕРЕННОЕ UB. Запуск только по lessons/15-debugging.md; сборка: make ub. */
#include <stdlib.h>

int main(void)
{
    int *owner = malloc(sizeof *owner);
    if (owner == NULL) {
        return 1;
    }
    *owner = 42;
    /* Копия указателя не удерживает объект живым, в отличие от владеющей ссылки Python. */
    int *alias = owner;
    free(owner);
    /* Это меняет только owner. alias остаётся недействительным указателем после free. */
    owner = NULL;
    /* Разыменование после освобождения — UB, даже если прежние байты ещё видны в памяти. */
    return *alias;
}
