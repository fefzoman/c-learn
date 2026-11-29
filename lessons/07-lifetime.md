# 07. Scope, Lifetime, the Stack, and the Heap

[Previous](06-arrays.md) · [Course](../README.md) · [Next](08-allocation.md)

**Goal:** To determine if an object exists at a given access point, regardless of the visibility of its name.

## Three Different Questions

**Scope** defines where an identifier is visible in the source code. **Storage duration** specifies the duration for which an object's memory is allocated. **Object lifetime** is the period during which the object exists and its memory is guaranteed to be accessible. **Linkage** answers the fourth question: do declarations in different places refer to the same entity? The lesson on linking returns to this distinction.

In Python, a reference typically keeps an object alive according to the runtime environment's memory management model. In C, a pointer does not extend the **lifetime** of an object. Once the object’s lifetime ends, the old pointer no longer grants access, even if the underlying bytes remain unchanged.

| Storage Duration | Typical Case | When Lifetime Ends |
|---|---|---|
| Automatic | Local variable without `static`, function parameter | When the corresponding block exits |
| Static | Object at the file level or local variable with `static` | When the program terminates |
| Allocated | Object in memory from `malloc` | When `free` or a successful `realloc` ends the old allocation |
| Thread | `_Thread_local` in C17 | When the corresponding thread terminates |

The table row about automatic storage refers to ordinary objects that are not variable-length arrays. For VLA, the start of the object's lifetime is associated with the declaration. Recursive calls create a new instance of an automatic object. A static object without an explicit initializer receives zero initialization: arithmetic zeros, null pointers, and corresponding initialization of nested elements. An uninitialized automatic scalar variable does not have this property.

## Stack and Heap – Implementation Model

A typical **stack frame** contains the data for a specific function call: parts of local variables, saved registers, return information, and other details according to the ABI. Multiple frames are active in recursive calls. An optimizer may remove a frame, inline a function, or place a variable in a register. ISO C does not require a physical **stack** and does not specify its growth direction.

**Heap** – a common term for an area or mechanism for dynamic memory allocation. `malloc` can use internal areas of the memory allocator, memory regions provided by the operating system, and caches. `free` returns the allocated block to the allocator, but it is not required to immediately reduce the memory consumption visible to the operating system by the process.

```mermaid
flowchart TD
    M["main: automatic pointer p"] --> H["Allocated object: lives until free"]
    M --> F["visit at depth 2: local variable"]
    F --> G["visit at depth 1: another variable"]
    G --> J["visit at depth 0: a third variable"]
    S["Static counter: entire program execution"]
```

Returning `&local` from a function does not preserve the local variable. After the return, the calling side cannot use this pointer as a pointer to a valid object. Return the value, store it in the memory of the calling side, or return a pre-allocated block with an agreement on who will call `free`.

A local variable with `static` survives the return from a function, but creates a shared state: multiple and concurrent calls require separate design. This is not a universal replacement for dynamic memory allocation.

### How to check the returned pointer

Not only ask "Where is the pointer declared?", but also "When will the object it points to cease to exist?". In `int *identity(int *p) { return p; }`, the pointer `p` disappears upon return, but the **value** of the pointer is returned, and the object of the calling side remains valid. However, in a function that returns the address of its own local variable, the variable in which the calling code receives the result may still be valid, but the original object may have already ceased to exist.

This question helps in choosing the API. If the caller only needs the result of the calculation, return the value. If a buffer needs to be filled, let the caller provide it and specify its size. If the size is not known in advance and the function allocates the block itself, agree on who will free it. Returning a pointer to a local `static` variable preserves the lifetime, but does not create a new object for each request: two consecutive calls can access the same state.

## Practice

[07_lifetime.c](../src/07_lifetime.c) prints the addresses of local variables in three recursive calls and the values of the static counter in consecutive calls.

```sh
make build/07_lifetime
./build/07_lifetime
```

Expect `ids=1,2`, with calls entering at depths 2→1→0 and returning at depths 0→1→2. Do not assume that this run guarantees a specific direction of stack growth.

1. Remove the `static` keyword, adding an initializer `counter = 0U`. Predict the values of the counter.
2. Draw the lifetime diagrams for the function that returns a pointer from `malloc`.
3. Can a variable be out of scope while the object remains alive? Provide an example.

<details>
<summary>Self-check</summary>

The automatic counter resets to zero with each call, so the values will become 1, 1. The local pointer variable within the memory allocation function disappears, while the allocated block remains with the calling function. A local variable with `static` persists even when its name is inaccessible from other functions.

</details>

**Further reading:** Chapter 2, *Scope*, *Storage Duration*, *Storage Class*; Chapter 6, *The Heap and Memory Managers*.
