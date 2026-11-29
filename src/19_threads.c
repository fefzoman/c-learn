/* POSIX threads and ISO C atomics. Build separately with make threads. */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* An ordinary or volatile unsigned int would still have a data race, which is undefined behavior in C. */
static atomic_uint total = 0U;

/* Pass context separately; a function pointer is not a closure. Keep the context alive through its last use. */
static void *worker(void *context)
{
    (void)context;
    for (unsigned int i = 0U; i < 10000U; ++i) {
        /*
         * This is one atomic read-modify-write operation. Separate loads and stores would not be equivalent.
         * Relaxed ordering does not publish other data. Here there is only a counter, read after joining.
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
        /* pthread_create returns an error code directly, not through errno or an exception. */
        int error = pthread_create(&workers[i], NULL, worker, NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_create: %s\n", strerror(error));
            status = EXIT_FAILURE;
            break;
        }
        ++created;
    }
    for (size_t i = 0; i < created; ++i) {
        /* A successful join guarantees completion; sleeping does not. */
        int error = pthread_join(workers[i], NULL);
        if (error != 0) {
            fprintf(stderr, "pthread_join: %s\n", strerror(error));

            /* If join fails, the thread may still be running. exit terminates the entire process. */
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
