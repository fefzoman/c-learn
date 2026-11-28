/*
 * CHAR_BIT — макрос количества битов в одном байте C, обычно 8.
 * sizeof считает байты: sizeof(char)==1, а sizeof(value)*CHAR_BIT — биты памяти value,
 * включая возможное заполнение. CHAR_BIT не является размером int.
 */
#include <limits.h>
#include <stdio.h>

int main(void)
{
    /* U задаёт беззнаковый целый тип; диапазон ограничен, в отличие от Python int. */
    unsigned int value = 0x1234U;
    /* &value — адрес value; &pointer — адрес самой переменной-указателя, это другой объект. */
    unsigned int *pointer = &value;
    /*
     * C разрешает читать представление любого объекта через unsigned char *.
     * Приведение меняет тип указателя, не тип value; const запрещает запись через bytes.
     */
    const unsigned char *bytes = (const unsigned char *)&value;
    /* %p требует void *; printf не проверяет тип аргумента во время выполнения. */
    printf("value=%u, address=%p\n", value, (void *)&value);
    printf("pointer=%p, pointer address=%p\n", (void *)pointer, (void *)&pointer);
    /* sizeof pointer — размер указателя, не объекта по адресу. Результат size_t печатается через %zu. */
    printf("object bytes=%zu, pointer bytes=%zu, bits per byte=%d\n",
           sizeof value, sizeof pointer, CHAR_BIT);
    /* Порядок байтов зависит от платформы; границы при обращении bytes[i] C автоматически не проверяет. */
    for (size_t i = 0; i < sizeof value; ++i) {
        /* Приведение к unsigned int согласует тип с %x; 02 задаёт минимум две цифры с ведущими нулями. */
        printf("byte[%zu]=%02x\n", i, (unsigned int)bytes[i]);
    }
    int n = 5;
    /* Для обычного int операнд sizeof не вычисляется: даже sizeof(n++) не увеличил бы n. */
    printf("sizeof(n)=%zu\n", sizeof n);
    printf("n=%d\n", n);
    return 0;
}
