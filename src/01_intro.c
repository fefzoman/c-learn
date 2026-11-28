#include <stdio.h>
#include <stdlib.h>

/* В C main возвращает код завершения процесса; void явно задаёт отсутствие параметров. */
int main(void)
{
    int count = 3;
    for (int i = 0; i < count; ++i) {
        printf("step=%d\n", i);
    }
    /*
     * sizeof возвращает размер в байтах, тип результата — size_t, формат — %zu.
     * __STDC_VERSION__ — макрос версии языка: для C17 это 201710L, тип long (%ld).
     * В отличие от Python, несоответствие типа аргумента формату printf может вызвать UB.
     */
    printf("sizeof(int)=%zu, C version=%ld\n", sizeof(int), __STDC_VERSION__);
    return EXIT_SUCCESS;
}
