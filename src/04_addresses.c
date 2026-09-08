#include <limits.h>
#include <stdio.h>

int main(void)
{
    unsigned int value = 0x1234U;
    unsigned int *pointer = &value;
    const unsigned char *bytes = (const unsigned char *)&value;
    printf("value=%u, address=%p\n", value, (void *)&value);
    printf("pointer=%p, pointer address=%p\n", (void *)pointer, (void *)&pointer);
    printf("object bytes=%zu, pointer bytes=%zu, bits per byte=%d\n",
           sizeof value, sizeof pointer, CHAR_BIT);
    for (size_t i = 0; i < sizeof value; ++i) {
        printf("byte[%zu]=%02x\n", i, (unsigned int)bytes[i]);
    }
    int n = 5;
    printf("sizeof(n)=%zu\n", sizeof n);
    printf("n=%d\n", n);
    return 0;
}
