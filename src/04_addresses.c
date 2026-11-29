/*
 * CHAR_BIT is the number of bits in one C byte, usually 8.
 * sizeof counts bytes: sizeof(char)==1, and sizeof(value)*CHAR_BIT counts the bits of storage for value,
 * including any padding. CHAR_BIT is not the size of int.
 */
#include <limits.h>
#include <stdio.h>

int main(void)
{
    /* The U suffix selects an unsigned integer type with a finite range, unlike Python int. */
    unsigned int value = 0x1234U;
    /* &value is the address of value; &pointer is the address of the pointer variable, a different object. */
    unsigned int *pointer = &value;
    /*
     * C lets you read any object's representation through unsigned char *.
     * The cast changes the pointer type, not the type of value. const prevents writes through bytes.
     */
    const unsigned char *bytes = (const unsigned char *)&value;
    /* %p requires void *. printf does not check the argument type at runtime. */
    printf("value=%u, address=%p\n", value, (void *)&value);
    printf("pointer=%p, pointer address=%p\n", (void *)pointer, (void *)&pointer);
    /* sizeof pointer is the size of the pointer, not the object it points to. Print size_t with %zu. */
    printf("object bytes=%zu, pointer bytes=%zu, bits per byte=%d\n",
           sizeof value, sizeof pointer, CHAR_BIT);
    /* Byte order depends on the platform. C does not automatically check the bounds of bytes[i]. */
    for (size_t i = 0; i < sizeof value; ++i) {
        /* The unsigned int cast matches %x; 02 prints at least two digits, padding with zeros if needed. */
        printf("byte[%zu]=%02x\n", i, (unsigned int)bytes[i]);
    }
    int n = 5;
    /* sizeof does not evaluate an ordinary int operand: even sizeof(n++) would leave n unchanged. */
    printf("sizeof(n)=%zu\n", sizeof n);
    printf("n=%d\n", n);
    return 0;
}
