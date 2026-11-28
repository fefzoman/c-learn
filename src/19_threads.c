/* POSIX pthreads + атомарные операции ISO C. Дополнительная сборка: make threads. */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Обычный unsigned int или volatile не устранил бы гонку данных; в C она приводит к UB. */
static atomic_uint total = 0U;

/* Контекст передаётся отдельно: указатель на функцию не является замыканием. Его данные должны жить до окончания доступа. */
static void *worker(void *context)
{
    (void)context;
    for (unsigned int i = 0U; i < 10000U; ++i) {
        /*
         * Это одна атомарная операция чтения-изменения-записи; отдельные load/store не заменяют её.
         * relaxed не публикует другие данные; здесь есть только счётчик, итог читается после join.
         */
        (void)atomic_fetch_add_explicit(&total, 1U, memory_order_relaxed);
    }
    return NULL;
}

int main(void)
{
    pthread_t workers[2];
    size_t created = 0;
    int status = EXIT_SUCCESS;
    for (size_t i = 0; i < 2; ++i) {
        /* pthread_create возвращает код ошибки напрямую, а не через исключение или errno. */
        int error = pthread_create(&workers[i], NULL, worker, NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            status = EXIT_FAILURE;
            break;
        }
        ++created;
    }
    for (size_t i = 0; i < created; ++i) {
        /* Успешный join устанавливает нужную границу завершения; сон такой гарантии не даёт. */
        int error = pthread_join(workers[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));

            /* При ошибке join нельзя считать поток завершённым; exit прекращает весь процесс. */
            exit(EXIT_FAILURE);
        }
    }
    if (status != EXIT_SUCCESS) {
        return status;
    }
    unsigned int result = atomic_load_explicit(&total, memory_order_relaxed);
    printf("total=%u\n", result);
    return result == 20000U ? EXIT_SUCCESS : EXIT_FAILURE;
}
