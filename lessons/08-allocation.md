# 08. Allocation, Reallocation, and Ownership

[Previous](07-lifetime.md) · [Course](../README.md) · [Next](09-strings.md)

**Goal:** Allocate, grow, and free memory with explicit responsibility and error handling.

## Memory Allocation Contract

`malloc(bytes)` from `<stdlib.h>` returns a `void *` to uninitialized memory or a null pointer on failure. In C, no casting is required: `int *p = malloc(count * sizeof *p)`. Using `sizeof *p` links the size of the element with the pointer type and does not require dereferencing during size calculation.

Before multiplying, ensure that `count <= SIZE_MAX / sizeof *p`. Otherwise, a large request could result in a small block. After `malloc`, check `p`, then initialize the elements before the first read. The allocated memory is suitable for types with standard alignment requirements, not exceeding `_Alignof(max_align_t)`. Types with increased alignment may require `aligned_alloc` or platform-specific functions.

`calloc(count, size)` allocates memory and sets all **bytes** to zero. For integer objects, this results in zero; ISO C does not guarantee that any null pointer or floating-point zero represents only zero bits. To initialize a composite object with values of the required types, use `{0}` or assignment. In a portable wrapper around the allocator, checking the product remains a useful explicit condition.

## Owner and Borrowed Pointer

The **owner** is responsible for freeing the resource. A **borrowed pointer** temporarily grants access to another object and does not transfer this responsibility. C does not encode **ownership** in the type system; it must be indicated in the interface and enforced manually.

```mermaid
stateDiagram-v2
    state "No allocated block" as Empty
    state "Memory allocated" as Allocated
    state "Data initialized" as Initialized
    [*] --> Empty
    Empty --> Allocated: malloc succeeds
    Allocated --> Initialized: write elements
    Initialized --> Initialized: read and write within bounds
    Initialized --> Empty: free
    Allocated --> Empty: free
```

`free(p)` is permissible for a NULL pointer or a valid pointer to the beginning of a still-active block obtained from a compatible allocator. It is not possible to free a local array, a pointer within block `p + 1`, or a block twice. After `free`, all pointers to it and within it become invalid for further use. `p = NULL` only corrects the state of the `p` variable, but not other copies of the pointer.

A **memory leak** occurs when a dynamically allocated block is no longer freed, for example, when the last owning pointer is lost. A leak itself is usually not undefined behavior, but it consumes resources. **Use-after-free** is accessing memory after it has been freed, which leads to undefined behavior.

## `realloc` as a replacement for a previously allocated block

`realloc(p, new_bytes)` with a non-zero size can move data. The contents of the first `min(old_size, new_size)` bytes are preserved; the added portion is not initialized. If `realloc` fails, the original block remains valid. Therefore, we save the result in a temporary pointer: otherwise, `p = realloc(p, ...)` could lose the only owner when returning NULL.

If `realloc` succeeds, the old allocation ends and any pointers to it become invalid, even if the new address appears the same. It is not possible to compare the saved old pointer with the new "for checking the move" after success. Instead, save the necessary **indices** beforehand, then obtain the pointers again.

For a zero size, special rules apply. In the case of an empty state, the state is `NULL` and a length/capacity of 0; the `free` function is used to free the memory. `realloc(p, 0)` is not used: C17 specifies special cases that are implementation-defined, and C23 makes a zero size undefined behavior. `aligned_alloc` has additional size and alignment contracts, including using a size that is a multiple of the alignment in portable calls.

### Three possible outcomes of a buffer growth

Let's assume there are three initialized elements and we need space for six. Let's analyze the transition to a change of ownership:

| Initial state | What remains after the operation |
|---|---|
| Size check fails | The `realloc` call was not made; the owner, capacity, and borrows remain unchanged |
| `realloc` returns NULL with a non-zero size | The original block with three elements still belongs to the previous owner and must be freed by it |
| `realloc` returns a non-NULL pointer | The owner takes the new pointer, the capacity becomes six, but only the first three elements are initialized; previous borrows are no longer used |

The length and capacity change at different points. After a successful growth, the fourth element can be **written**, but the length becomes four only after the write. If the length is set to the new capacity immediately, the code will consider the uninitialized elements as ready to be read. In [the project](18-project.md), this order can be seen in `intvec_push`.

## Practice

[08_allocation.c](../src/08_allocation.c) allocates space for three `int` elements, increases the block to six elements, and initializes a new part.

```sh
make build/08_allocation
./build/08_allocation
```

Expected result: `first=1, last=0, count=6`.

1. For each return path from the function, indicate who owns the block and where it is released.
2. Implement `make_zeros(size_t count)` with documented behavior for zero elements and allocation failure.
3. Design a way to preserve the "selected element" when the dynamic array grows, without retaining the old pointer within the block.

<details>
<summary>Self-check</summary>

Store the index of the selected element, check it against the new length, and take `new_data + index` after growth. A NULL return from `make_zeros(0)` can be considered a successful, but empty, result, but the caller must use `count` to distinguish that case from allocation failure. Another option is to return the success indicator and the pointer separately.

</details>

**Further reading:** Chapter 6, *Memory Management*, *Memory States*, *Flexible Array Members*. A full dynamic array is in Lesson 18.
