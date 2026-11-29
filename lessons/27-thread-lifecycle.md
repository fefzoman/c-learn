# 27. Thread Lifecycle, Liveness, and Sequential Consistency

[Previous](26-recursive-descent.md) · [Course](../README.md) · [Reading map](book-map.md)

In [lesson 24](24-control-concurrency.md), a thread passed a value, and `join` told the caller when the thread finished. What if you cannot use `join`? Then you have to answer three questions independently: **when is the result ready**, **who still uses the context**, and **what makes the changes visible to the reader**?

## A counter per thread, a shared completion protocol

An object declared with `_Thread_local` in C17, or `thread_local` in C23, has a separate instance in each thread. In [27_detached.c](../src/27_detached.c), two workers each increment their own counter twice. Each sees the sequence 1, 2, while the main thread’s counter stays at 42. Don’t pass a pointer to a thread-local object as shared storage. Access from another thread is implementation-defined, and the object’s lifetime ends when its thread terminates. ISO C provides `tss_create`, `tss_set`, and thread-exit destructors for dynamic thread-specific bindings. This is a separate interface, not a destructor for an ordinary `_Thread_local` variable.

The example creates detached POSIX threads with `PTHREAD_CREATE_DETACHED`. Their system resources are released on termination, and you cannot use `pthread_join` on them. For a running joinable thread, you can choose `pthread_detach` instead of `pthread_join`. ISO C provides `thrd_detach` for the same purpose. Neither detaching a thread nor allowing its function to return establishes a protocol for reading its result.

The main thread waits until the mutex-protected counter `remaining` reaches zero. Each worker writes its result, decrements the counter, and notifies the waiter. After it releases the mutex, it no longer uses its job. The main thread can therefore safely read and then destroy the array of jobs once it leaves the wait, **without assuming** that both workers have finished all system cleanup. For complex contexts, keeping a `join` is usually simpler. Don’t detach a thread just to avoid waiting. Returning from `main` terminates the whole process. Calling `pthread_exit` terminates only the calling thread and does not extend the lifetime of its local variables.

~~~sh
make LDLIBS=-pthread build/27_detached
./build/27_detached
~~~

Expect `workers=12,12 main=42`. The output shows that the counters are independent. The protocol explains why the job storage remains available until its last use.

Imagine reading the results in `main` immediately after creating the workers. The job array is still alive, but the result writes no longer happen before the reads. That is a different error from freeing the array too early. In the correct protocol, a worker writes its result and records completion under the mutex. The main thread acquires the same mutex, observes zero remaining jobs, and can read the data. Check both requirements: the memory is still alive, and each write is ordered before its read.

## Liveness: Who can take the next step?

Freedom from data races does not guarantee progress. Reason through these cases without running code that can hang:

| State | Why progress stopped | Fix |
|---|---|---|
| Thread A holds lock L and waits for R. Thread B holds R and waits for L. | There is a cycle: neither thread can release its first lock. | Acquire L before R on **every** path. This breaks the cycle but does not guarantee fair scheduling. |
| The queue is empty, consumers are waiting, and the last producer has left. | No thread remains to make the predicate “data is available” true. | Set `closed` under the mutex and wake all waiters. Wait only while the queue is empty and open. Drain any queued elements before reporting closure. |

For a timed wait, set one absolute deadline for the whole operation and reuse it after each wake-up. A fresh deadline on every iteration may never expire. Use the condition variable’s configured clock. On timeout, recheck the predicate under the mutex because it may have changed at the deadline. A timeout does not prove deadlock. It bounds the wait and gives you a chance to handle failure.

**Self-check:** Both threads now use `mtx_trylock` for the second lock. If it fails, each releases the first lock and immediately retries. Can both threads keep running without finishing? Yes. If their retries line up, they can repeatedly yield to each other. That is **livelock**, not waiting on a held lock. A fixed acquisition order prevents this pattern but still does not guarantee that a particular thread will acquire a constantly contested lock. That lack of progress is called starvation.

## What makes writes visible?

The table uses ISO C names. In the POSIX examples, the corresponding `pthread_*` operations handle creation, joining, mutexes, condition variables, and one-time initialization.

| Publishing event | Observing event | What is ordered |
|---|---|---|
| Successful creation with `thrd_create` | The new thread enters its start function | The new thread can see writes before creation. Subsequent changes need separate synchronization. |
| Thread termination, including thread-specific storage cleanup | A successful `thrd_join` of that thread | The joiner can see the worker’s results. Joining one thread does not order an unrelated third thread. |
| Completion of the `call_once` initializer | Another call with the same flag returns | Initialization is complete. Later changes are not automatically protected. |
| `mtx_unlock`, or releasing the lock inside `cnd_wait` | The next successful acquisition of the same lock, including on return from the wait | Writes made while holding the mutex are visible to its next owner. Notification wakes a waiter; the mutex publishes the state. |
| Deallocation of a memory region | A subsequent allocation of **the same** region by the standard allocator | The allocator’s actions on the region are ordered. The previous object’s lifetime ended; its contents cannot be read. This is not a channel for passing user data. |

Compare the table with the code: the wait for `remaining == 0` communicates state through the mutex. Calling `pthread_detach` does not replace any operation in the table.

## One total order: an experiment with two atomics

Both atomic objects start at zero. The first worker stores `x = 1` and loads `y`; the second stores `y = 1` and loads `x`. Operations with `memory_order_relaxed` are atomic but don’t impose a common order across the two objects, so both loads can return 0. Even a release store and acquire load in each thread allow this outcome. Loads that read zero do not observe either release store and do not establish the necessary relationships.

If **all four** operations use `memory_order_seq_cst`, they are in one total order consistent with each thread’s order. For the first worker to see 0, its load of `y` must precede the store `y = 1`. For the second worker to see 0, its load of `x` must precede the store `x = 1`. Together those requirements form a cycle:

~~~text
write x=1 → read y=0 → write y=1 → read x=0 → write x=1
~~~

A single total order cannot contain a cycle. The outcome 0/0 is therefore forbidden for this sequentially consistent version, although other results are possible. Don’t assume the same guarantee when mixing in weaker operations.

Save this as `src/exercises/store_buffer.c` and build it with `cc -std=c17 -O2 -pthread src/exercises/store_buffer.c -o build/store_buffer`.

~~~c
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

static atomic_int cells[2];
static int seen[2];
static memory_order order;

static void check(int error)
{
    if (error != 0) {
        fprintf(stderr, "pthread error %d\n", error);
        exit(EXIT_FAILURE);
    }
}

static void *observe(void *context)
{
    unsigned i = *(const unsigned *)context;
    atomic_store_explicit(&cells[i], 1, order);
    seen[i] = atomic_load_explicit(&cells[1U - i], order);
    return NULL;
}

static unsigned run_test(memory_order chosen)
{
    unsigned both_zero = 0;
    order = chosen;
    for (unsigned trial = 0; trial < 200; ++trial) {
        pthread_t left, right;
        unsigned ids[] = {0, 1};
        atomic_store_explicit(&cells[0], 0, memory_order_relaxed);
        atomic_store_explicit(&cells[1], 0, memory_order_relaxed);
        check(pthread_create(&left, NULL, observe, &ids[0]));
        check(pthread_create(&right, NULL, observe, &ids[1]));
        check(pthread_join(left, NULL));
        check(pthread_join(right, NULL));
        both_zero += seen[0] == 0 && seen[1] == 0;
    }
    return both_zero;
}

int main(void)
{
    unsigned relaxed = run_test(memory_order_relaxed);
    unsigned sequential = run_test(memory_order_seq_cst);
    printf("both zero: relaxed=%u seq_cst=%u\n", relaxed, sequential);
    return sequential == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Here `join` makes `seen[]` visible to `main`, but it cannot change loads that already took place. The test must report `seq_cst=0`. It might also report `relaxed=0`: the scheduler and hardware need not show every allowed outcome, and 200 runs do not replace reasoning about memory order.

**Further reading:** Modern C, §§20.3, 20.6–20.7, 21.1–21.4. **Language rules:** [WG14 N3096 draft, §§7.17.3 and 7.28](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3096.pdf).
