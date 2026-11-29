#include <stddef.h>
#include <stdio.h>

/* The ABI determines long and pointer sizes, alignment, and padding. "64-bit" alone does not specify them. */
struct Message {
    char kind;
    long value;
    void *context;
};

/* The struct is passed and returned by value. The ABI determines how that happens at machine level. */
static struct Message changed(struct Message message)
{
    message.value = 42L;
    return message;
}

int main(void)
{
    struct Message original = {.kind = 'A', .value = 1L, .context = NULL};
    /* Changing the copy does not change original. A copied pointer would still refer to the same object. */
    struct Message copy = changed(original);
    printf("int=%zu long=%zu pointer=%zu size_t=%zu\n",
           sizeof(int), sizeof(long), sizeof(void *), sizeof(size_t));
    /* sizeof, _Alignof, and offsetof give size, alignment, and member offset as size_t (%zu). */
    printf("Message size=%zu alignment=%zu value offset=%zu\n",
           sizeof original, _Alignof(struct Message), offsetof(struct Message, value));
    printf("original=%ld returned=%ld\n", original.value, copy.value);
    return 0;
}
