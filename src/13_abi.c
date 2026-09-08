#include <stddef.h>
#include <stdio.h>

struct Message {
    char kind;
    long value;
    void *context;
};

static struct Message changed(struct Message message)
{
    message.value = 42L;
    return message;
}

int main(void)
{
    struct Message original = {.kind = 'A', .value = 1L, .context = NULL};
    struct Message copy = changed(original);
    printf("int=%zu long=%zu pointer=%zu size_t=%zu\n",
           sizeof(int), sizeof(long), sizeof(void *), sizeof(size_t));
    printf("Message size=%zu alignment=%zu value offset=%zu\n",
           sizeof original, _Alignof(struct Message), offsetof(struct Message, value));
    printf("original=%ld returned=%ld\n", original.value, copy.value);
    return 0;
}
