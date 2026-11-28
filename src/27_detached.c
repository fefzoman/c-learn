#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

static _Thread_local unsigned visits;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t ready = PTHREAD_COND_INITIALIZER;
static unsigned remaining = 2;

static void check(int error)
{
    if (error != 0) {
        fprintf(stderr, "pthread error %d\n", error);
        _Exit(EXIT_FAILURE);
    }
}

static void *work(void *context)
{
    unsigned *result = context;
    unsigned first = ++visits;
    unsigned second = ++visits;

    check(pthread_mutex_lock(&lock));
    *result = 10U * first + second;
    --remaining;
    check(pthread_cond_signal(&ready));
    check(pthread_mutex_unlock(&lock));
    return NULL;
}

int main(void)
{
    pthread_attr_t attr;
    pthread_t worker;
    unsigned results[2];

    visits = 42;
    check(pthread_attr_init(&attr));
    check(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED));
    check(pthread_create(&worker, &attr, work, &results[0]));
    check(pthread_create(&worker, &attr, work, &results[1]));
    check(pthread_attr_destroy(&attr));

    check(pthread_mutex_lock(&lock));
    while (remaining != 0) {
        check(pthread_cond_wait(&ready, &lock));
    }
    check(pthread_mutex_unlock(&lock));

    if (printf("workers=%u,%u main=%u\n", results[0], results[1], visits) < 0) {
        return EXIT_FAILURE;
    }
    return results[0] == 12 && results[1] == 12 && visits == 42
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
