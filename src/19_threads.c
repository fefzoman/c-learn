/* POSIX threads API + ISO C11 atomics. Optional target: make threads. */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static atomic_uint total = 0U;

static void *worker(void *context)
{
    (void)context;
    for (unsigned int i = 0U; i < 10000U; ++i) {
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
        int error = pthread_create(&workers[i], NULL, worker, NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            status = EXIT_FAILURE;
            break;
        }
        ++created;
    }
    for (size_t i = 0; i < created; ++i) {
        int error = pthread_join(workers[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));
            /* Cannot prove worker termination: terminate the process. */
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
