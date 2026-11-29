# 24. Nonlocal Jumps, Signals, and Synchronization Protocols

[Previous](23-storage-extensions.md) · [Course](../README.md) · [Next](25-engineering.md)

Returning an error normally gives the caller a chance to close a file or free memory. A nonlocal jump, a signal, and waking another thread affect the usual execution order in different ways. To choose the right mechanism, first decide which code still owns the state.

## Jumping without ordinary returns

The macro `setjmp` saves an active function’s context. The function `longjmp` returns control to that point with a nonzero result; passing 0 produces 1. Use `setjmp` in an allowed condition such as `if (setjmp(recovery) == 0)`, not as a variable initializer. Don’t jump back to a function that has already returned or to another thread. There is also a restriction if the `setjmp` call was inside the scope of an identifier with a variably modified type and execution has since left that scope.

The skipped functions do not run cleanup. In the function that called `setjmp`, an automatic variable without `volatile` that changed after the save has an indeterminate value after the jump. Returning an error is usually simpler. If a jump is necessary, decide ahead of time where recovery happens and who owns the resources. The example below acquires no resource and passes the result through the jump rather than through a modified local variable.

~~~c
#include <setjmp.h>
#include <stdlib.h>

static void stop(jmp_buf recovery)
{
    longjmp(recovery, 2);
}

int main(void)
{
    jmp_buf recovery;
    switch (setjmp(recovery)) {
    case 0:
        stop(recovery);
        return EXIT_FAILURE;
    case 2:
        return EXIT_SUCCESS;
    default:
        return EXIT_FAILURE;
    }
}
~~~

Save this as `src/exercises/jump.c` and build it with `cc -std=c17 src/exercises/jump.c -o build/jump`. It should exit with status 0. What if you open a file between the save and the jump? The jump doesn’t close it. Keep ownership outside the skipped region or return normally and clean up.

## A signal handler notifies the main code

An asynchronous signal can interrupt code in the middle of a library call. Don’t call `printf`, the allocator, or lock functions from the handler. In this portable, single-threaded example, the handler assigns to a `volatile sig_atomic_t` flag. The main code checks it and exits normally. This is not a way for threads to communicate. On POSIX, real handlers are normally installed with `sigaction`; the async-signal-safe contract limits what they can do. Don’t move the previous example’s `longjmp` into an asynchronous handler.

~~~c
#include <signal.h>
#include <stdlib.h>

static volatile sig_atomic_t interrupted;

static void request_stop(int sig)
{
    (void)sig;
    interrupted = 1;
}

int main(void)
{
    if (signal(SIGINT, request_stop) == SIG_ERR || raise(SIGINT) != 0) {
        return EXIT_FAILURE;
    }
    return interrupted ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Save this as `src/exercises/stop.c` and build it with `cc -std=c17 src/exercises/stop.c -o build/stop`. Calling `raise` lets you exercise the handler without pressing Ctrl+C. The flag records that a signal occurred, not how many signals occurred.

## Passing a value with a condition variable

The [producer–consumer example](../src/24_mailbox.c) passes one integer. One mutex protects both the value and the predicate “the slot is full.” If the consumer arrives first, `pthread_cond_wait` atomically releases the mutex and begins waiting; it reacquires the mutex before returning. If the producer arrives first, the consumer sees that the predicate is already true. A notification is not stored as a substitute for the predicate. After each wake-up, check the predicate again in a loop.

Each thread calls `pthread_once` before reading the shared offset. The producer adds the offset and the consumer subtracts it. Initialization runs once, and calls that return see the initialized state. The ISO C facilities `call_once`, `mtx_t`, and `cnd_t` serve similar roles; the example uses POSIX.

If the protocol supports closing the mailbox, the consumer waits only while it is empty **and** still open. The thread that closes it changes the state under the mutex and wakes all waiters with `pthread_cond_broadcast`. For a bounded wait, use `pthread_cond_timedwait` with an absolute deadline on the condition variable’s configured clock. Don’t wait for a thread with `join` while holding a mutex it needs.

~~~sh
make LDLIBS=-pthread build/24_mailbox
./build/24_mailbox
~~~

Expect `received=42`. Try reversing which thread starts first without assuming any delays. The result should stay the same whichever thread arrives first.

To reason about the protocol, imagine removing the notification or the predicate. Without notification, a consumer that is already waiting may not wake after the store. Without a predicate, a notification sent before the wait leaves no record that the value is ready. Checking with `if` instead of `while` could let the consumer read after a wake-up while the slot is still empty. The mutex protects the state, the predicate says whether the consumer can proceed, and the notification gives it a reason to check again.

## Publication with release and acquire

Unlike the counter in [lesson 19](19-threads-atomics.md), this example must publish a **different**, non-atomic field. The only producer writes the field, then sets a flag with a release operation. The only reader accesses the field after an acquire load that observes the value from that release store. Together the operations make the field write happen before the read. Replacing either operation with relaxed ordering removes that guarantee. An additional `join` in the calling thread does not reorder a read the worker already performed.

~~~c
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdlib.h>

static atomic_bool ready = false;
static int payload;
static int received;

static void *read_once(void *arg)
{
    (void)arg;
    while (!atomic_load_explicit(&ready, memory_order_acquire)) {
        // shortcut: brief busy-wait only; use a mutex and condition variable for longer waits.
    }
    received = payload;
    return NULL;
}

int main(void)
{
    pthread_t reader;
    if (pthread_create(&reader, NULL, read_once, NULL) != 0) {
        return EXIT_FAILURE;
    }
    payload = 42;
    atomic_store_explicit(&ready, true, memory_order_release);
    if (pthread_join(reader, NULL) != 0) {
        return EXIT_FAILURE;
    }
    return received == 42 ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Save this as `src/exercises/publish.c` and build it with `cc -std=c17 -pthread src/exercises/publish.c -o build/publish`. The flag is set only once, the data does not change after publication, and `join` separately orders the read of `received` from `main`. Do not reuse the flag for another message without a new protocol. Repeated runs check the example’s result, but the guarantee follows from the ordering rules, not from what you observe the scheduler doing.

Next, [lesson 27](27-thread-lifecycle.md) separates result readiness from thread termination and compares memory orders across two atomic objects.

**Further reading:** Modern C, §§19.5–19.6, 20.2–20.7, 21.1–21.4.
