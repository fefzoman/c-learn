# 17. Callbacks, Qualifiers, and Performance

[Previous](16-c23.md) · [Course](../README.md) · [Next](18-project.md)

**Goal:** Pass behavior with a function pointer and understand the promises a programmer makes to the compiler.

## Function pointers

The declaration `int (*compare)(const void *, const void *)` describes a pointer to a function that takes two generic object pointers and returns `int`. The parentheses around `*compare` matter; without them the declaration means something else. Calling `compare(a, b)` invokes the function through the pointer. An expression that designates a function can convert to a pointer to it.

A **callback** is a function you pass to another component for it to call when needed. In Python, you can pass a callable or a closure that carries state. An ordinary C function pointer does not carry an environment. An interface that needs state often passes a separate `void *context`. The caller and callback must agree on its actual type, ownership, and lifetime. Standard `qsort` has no context argument, and platform-specific variants differ.

```mermaid
flowchart LR
    A["Array, count, and element size"] --> Q["qsort"]
    P["Pointer to compare_ints"] --> Q
    Q --> C["Comparator receives element addresses"]
    C --> R["Negative, zero, or positive"]
```

In [17_callbacks.c](../src/17_callbacks.c), the comparator converts its arguments from `const void *` back to `const int *` and reads the elements. It returns a negative number, zero, or a positive number to describe their order. Using `return a - b` risks signed overflow. The expression `(a > b) - (a < b)` produces only −1, 0, or 1. The function `qsort` does not guarantee a stable sort: equal elements need not keep their original order. The name does not require an implementation to use a particular algorithm.

## const, restrict, volatile, _Atomic

A **type qualifier** refines the properties of a type and how data is accessed. The qualifier `const` restricts modification through that access path. The qualifier `restrict` promises that access to modified objects during a block follows certain paths. The compiler can use the promise to optimize. It is not an allocator option or a runtime check.

The teaching example `copy_ints` uses a contract simpler than the full `restrict` rule: its source and destination ranges must not overlap. That is sufficient for this copy. In general, `restrict` does not mean “no equal addresses anywhere in the program.” It concerns accesses during a particular execution of the block and expressions based on the qualified pointer. Breaking the promise can cause undefined behavior.

The qualifier `volatile` gives accesses special significance to the abstract machine and implementation, for example when using device registers. It does not make a compound operation atomic or synchronize threads. Do not use `volatile` in place of a mutex or atomic operations.

The keyword `_Atomic` and the header `<stdatomic.h>` provide atomic operations and memory ordering rules. Even if an individual CPU instruction looks indivisible, concurrent reads and writes to an ordinary variable can violate C’s memory model. An invariant spanning multiple fields usually needs a mutex. [Lesson 19](19-threads-atomics.md) provides a working example and explains happens-before.

### Why partial overlap matters

Consider a forward copy that reads `src[i]` and writes `dst[i]` at each step. With `src = a`, `dst = a + 1`, and starting values `{1, 2, 3}`, the first write replaces 2 with 1. The second read now sees that 1, so the loop reads 1 twice instead of copying the original pair `{1, 2}`. If the parameters are qualified with `restrict` and the same elements are read and modified through them, this call breaks the contract. The result is no longer predictable by tracing the ordinary loop.

The check `src != dst` does not rule out overlap. In this example the pointers differ. For copying object representations where overlap is permitted, use `memmove` instead of `memcpy`. For a custom transformation, state whether ranges may overlap and implement that behavior.

## Measure performance after getting it right

The keyword `inline` does not require substitution in the machine code. The qualifier `restrict` does not guarantee a speedup. Choose an algorithm and data layout, then measure an optimized build on representative inputs. Timing a debug build, a tiny input, or a loop whose result is optimized away tells you little about the real task. Applying `volatile` just to prevent elimination changes the workload and does not replace a well-designed experiment.

Traversing an array in order is often cache-friendly. A linked structure adds pointer chasing and separate allocations. The actual benefit depends on the access pattern and data size. Geometric growth of a dynamic array reduces the frequency of reallocations; the next lesson connects that to a complexity estimate.

## Practice

```sh
make build/17_callbacks
./build/17_callbacks
```

Expect `-1 2 3`. The example’s `copy_ints` uses two different arrays and honors the nonoverlap contract.

1. Write a descending comparator that does not subtract the original values.
2. Design `for_each` to take a callback and context pointer. Specify who owns the context and whether the function can retain it after returning.
3. Explain why replacing `int counter` with `volatile int counter` does not fix concurrent `counter++` operations.

<details>
<summary>Self-check</summary>

Use `(a < b) - (a > b)` for a descending comparison. A synchronous `for_each` can borrow a context without retaining it; an asynchronous interface needs a different lifetime contract. The expression `counter++` reads, modifies, and writes the value, while `volatile` supplies no inter-thread synchronization.

</details>

**Further reading:** Effective C, chapter 2, *Type Qualifiers*; Modern C, §§11.4, 16.1–16.4, 18.1.5–18.1.6, and chapters 20–21.
