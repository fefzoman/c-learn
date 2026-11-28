#include <stddef.h>
#include <stdio.h>

/* Размеры long и указателя, выравнивание и заполнение зависят от ABI; «64 бита» не определяет их все. */
struct Message {
    char kind;
    long value;
    void *context;
};

/* Структура передаётся и возвращается по значению; ABI определяет машинный способ передачи. */
static struct Message changed(struct Message message)
{
    message.value = 42L;
    return message;
}

int main(void)
{
    struct Message original = {.kind = 'A', .value = 1L, .context = NULL};
    /* Изменение параметра-копии не меняет original; указатели внутри копировались бы без копирования их объектов. */
    struct Message copy = changed(original);
    printf("int=%zu long=%zu pointer=%zu size_t=%zu\n",
           sizeof(int), sizeof(long), sizeof(void *), sizeof(size_t));
    /* sizeof — размер, _Alignof — выравнивание, offsetof — смещение поля; все возвращают size_t (%zu). */
    printf("Message size=%zu alignment=%zu value offset=%zu\n",
           sizeof original, _Alignof(struct Message), offsetof(struct Message, value));
    printf("original=%ld returned=%ld\n", original.value, copy.value);
    return 0;
}
