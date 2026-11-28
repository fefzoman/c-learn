#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t available = PTHREAD_COND_INITIALIZER;
static pthread_once_t initialized = PTHREAD_ONCE_INIT;

static int base;
static int full;
static int slot;
static int received;

static void check(int error, const char *operation)
{
    if (error != 0) {
        fprintf(stderr, "%s: error %d\n", operation, error);
        exit(EXIT_FAILURE);
    }
}

static void initialize(void)
{
    base = 40;
}

static void *consume(void *context)
{
    (void)context;
    check(pthread_once(&initialized, initialize), "pthread_once");
    check(pthread_mutex_lock(&mutex), "pthread_mutex_lock");
    while (!full) {
        check(pthread_cond_wait(&available, &mutex), "pthread_cond_wait");
    }
    received = slot - base;
    check(pthread_mutex_unlock(&mutex), "pthread_mutex_unlock");
    return NULL;
}

int main(void)
{
    pthread_t consumer;
    check(pthread_create(&consumer, NULL, consume, NULL), "pthread_create");
    check(pthread_once(&initialized, initialize), "pthread_once");

    check(pthread_mutex_lock(&mutex), "pthread_mutex_lock");
    slot = base + 42;
    full = 1;
    check(pthread_cond_signal(&available), "pthread_cond_signal");
    check(pthread_mutex_unlock(&mutex), "pthread_mutex_unlock");

    check(pthread_join(consumer, NULL), "pthread_join");
    check(pthread_cond_destroy(&available), "pthread_cond_destroy");
    check(pthread_mutex_destroy(&mutex), "pthread_mutex_destroy");
    return printf("received=%d\n", received) >= 0 && received == 42
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
