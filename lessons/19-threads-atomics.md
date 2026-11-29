# 19. Threads, Atomic Operations, and Memory Consistency

[Previous](18-project.md) · [Course](../README.md) · [Glossary](glossary.md) · [Next](20-runtime-numerics.md)

**Goal:** Recognize a data race and explain what synchronizes the threads. This lesson draws on chapters 20–21 of Modern C and assumes you’ve completed lessons 01–18.

## Shared memory, separate execution

**Threads** in one process share its address space and can hold pointers to the same objects. Each has its own sequence of execution and typically its own stack. A worker can access a caller’s local variable only while that object is alive. Starting a thread does not extend the object’s lifetime. An execution thread is not the I/O stream discussed in lesson 11.

Don’t transfer assumptions about the Python runtime or the GIL to C. A **data race** occurs when different threads make conflicting accesses to the same memory location, at least one access changes it, at least one is non-atomic, and neither is ordered before the other by happens-before. In C, a data race is undefined behavior. That is a stronger claim than “a counter increment might sometimes be lost.”

A **race condition** is any logical problem that depends on the timing and order in which things happen. It can occur even in a program with no data race. Two separate atomic operations to check a balance and then debit it, for example, do not form one transaction.

## Happens-before and synchronization

Within a thread, reason about which computations are sequenced before others. Synchronization supplies ordering across threads. Together these relations let you establish **happens-before**. A delay on the clock or a call to `sleep` does not by itself establish that relation.

```mermaid
flowchart TD
    A["main: initialize shared data"] --> B["Start thread 1"]
    A --> C["Start thread 2"]
    B --> D["Atomically increment the counter"]
    C --> E["Atomically increment the counter"]
    D --> J["main: join both threads"]
    E --> J
    J --> R["Read the final result"]
```

A **mutex** protects a critical section and can preserve an invariant across several fields if every access follows the same locking protocol. A **condition variable** lets a thread wait for a condition. Check that condition in a loop under the mutex, because waking up does not guarantee it is true. Use a consistent lock acquisition order to prevent cycles of waiting, called **deadlock**. Thread storage duration gives each thread its own data, but pointers to that data still have lifetime restrictions.

**Atomic operations** perform indivisible actions on atomic objects under a specified memory order. The function-like operation `atomic_fetch_add` is one read-modify-write. A separate atomic load and store do not amount to an atomic increment. An atomic type need not be **lock-free**; the implementation can use internal locks.

## Memory orders

The default for atomic operations is **sequential consistency**. Release and acquire operations can publish data: writes by a producer before a release are ordered before reads by a consumer after an acquire that observes that publication. Using the names acquire and release is not enough; the operations must establish the required relationship.

**Relaxed** ordering preserves atomicity and the modification order of the atomic object itself, but does not publish related non-atomic data. In this example the workers only increment one counter, and the main thread reads it after joining them. Relaxed ordering suffices. If you use the counter as a “buffer ready” flag, you need a different synchronization protocol.

### Individual atomics do not make an algorithm atomic

Suppose two threads each perform a separate atomic load and then an atomic store of `loaded + 1`. Both can load 0 and then store 1. There is no data race, yet the expected total of 2 is lost even with sequential consistency. With `atomic_fetch_add`, the read and update are a single operation. One thread increments 0 to 1 and the other increments 1 to 2. The main thread only needs the final number, and joining both workers establishes that all increments are finished. That is why `relaxed` is enough in this example.

If the workers instead update a pair of fields, `count` and `sum`, making each field atomic is not sufficient. A reader could see the new `count` and the old `sum`. Start with one mutex: the writer changes both fields under the lock, and the reader takes the same lock to see a consistent pair. The right protocol depends on what an observer must see as one indivisible state.

## Practice: ISO C and POSIX

The example [19_threads.c](../src/19_threads.c) uses **ISO C atomics** from `<stdatomic.h>` and **POSIX threads** for creation and joining on macOS or Linux. This part of the course is platform-dependent. The ISO C thread interface provides `<threads.h>`, `thrd_create`, `thrd_join`, `mtx_t`, and `cnd_t`; availability depends on the implementation. Don’t mix the two interfaces’ contracts or types.

```sh
make threads
./build/19_threads
```

Expect `total=20000`. The example handles creation errors and waits only for threads that were successfully started. POSIX thread functions return error codes directly. Don’t read them from `errno` as you would for `strtol`.

On a supported platform, you can use [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html) for additional diagnostics:

```sh
make BUILD=build/tsan CFLAGS='-O1 -g -fsanitize=thread' LDFLAGS='-fsanitize=thread' threads
./build/tsan/19_threads
```

Build TSan separately from ASan. Support depends on the platform and runtime, and the regular `make check` does not run this optional build. TSan cannot prove the absence of every race condition or deadlock.

## Exercises

1. Explain why `volatile unsigned int total` with ordinary `++` cannot replace an atomic increment.
2. Add a mutex-protected pair, `count` and `sum`. Write down the invariant every reader should observe.
3. Describe the lifetime of a borrowed context. When can the main thread leave its block or free the allocation?
4. How do the ordering requirements of a statistics counter differ from those of a flag that publishes data?

<details>
<summary>Self-check</summary>

The qualifier `volatile` does not prevent data races. Read and update shared fields under the same locking protocol. The context must remain alive while a worker can use it; a successful `pthread_join` gives you a clear point after which the worker is done. Relaxed ordering can count increments correctly, but it does not by itself make data promised by a flag visible.

</details>

**Further reading:** Modern C, §§19.2, 20.1–20.7, 21.1–21.4. Find working examples of a condition variable, one-time initialization, and release/acquire publication in [lesson 24](24-control-concurrency.md).
