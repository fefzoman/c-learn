# 05. Pointers, Dereferencing, and `const`

[Previous](04-objects-addresses.md) · [Course](../README.md) · [Next](06-arrays.md)

**Goal:** To read pointer declarations and explicitly access other objects.

## A pointer is a typed value

`int *p = &a` declares a **pointer to an integer**. `&a` obtains the address, and `*p` performs **dereferencing** and refers to the object at that address. The expression `*p = 9` writes the value 9 to this object. The symbol `*` in the declaration and in the expression have different roles.

An **lvalue** is an expression that designates an object; `a` and `*p` can be modifiable lvalues. Determining which object an expression refers to and reading its value is not always a single operation: the left-hand side of an assignment primarily determines the write location.

The declaration `int *p, q` creates one pointer and one `int`. For clarity, declare them separately. A non-null pointer does not guarantee that dereferencing is valid: you need the correct object type, appropriate alignment, valid lifetime, boundary checks, and read/write permissions.

A **null pointer** does not point to any object or function. In C17, we typically use `NULL`; in C23, there is `nullptr`. Dereferencing a null pointer is undefined behavior. A null pointer value does not require an all-zero representation.

## Modifying Data and Modifying the Pointer

In [05_pointers.c](../src/05_pointers.c), the `swap(int *left, int *right)` function receives copies of two addresses and modifies the original objects through dereferencing. This is still passing by value. Assigning `left = right` inside the function would only modify the function's local pointer.

To modify the caller’s pointer, the `redirect` function takes an `int **slot`: a pointer to an object that itself contains a pointer. Writing `*slot = target` modifies the value in this object. This type of output parameter is common in C interfaces.

```mermaid
flowchart LR
    S["slot: int **"] --> P["p: int *"]
    P --> A["a: int"]
    T["target: int *"] --> B["b: int"]
    P -. "after redirect" .-> B
```

## `const` and `void *`

| Declaration | What is prohibited through this name |
|---|---|
| `const int *p` | Modify the object through `*p`; `p` itself can be reassigned |
| `int *const p` | Reassign `p`; the object at this address can be modified |
| `const int *const p` | Both operations |

Accessing through `const` does not make the original mutable object immutable for the entire program: another pointer can still modify it. If the object itself was defined as `const`, attempting to modify it after removing the `const` qualifier results in undefined behavior. The conversion does not change the object's properties.

### Why `int **` cannot be replaced with `const int **`

Suppose there is a mutable `int value`, a pointer `int *p = &value`, and a separate constant object `const int limit = 10`. The value of `p` can be copied into `const int *view`: writing through `view` is prohibited, and the value of `p` remains unchanged. However, if it were allowed to assign `&p` to a variable `const int **slot`, then a legal write for the `slot` type, `*slot = &limit`, would place the address of the constant object into `p`. After this, the write `*p = 20` would appear to be valid, even though modifying `limit` is not allowed. This is precisely the loophole that the language prevents. Do not bypass the constraint with a cast; instead, create a separate variable of type `const int *` and pass its address.

`void *` is a universal pointer **to an object**. In C, a pointer to an object can be converted to and from `void *` while maintaining equality. You cannot directly read the value or perform pointer arithmetic through `void *`: the size of the element is unknown. A pointer to a function is a separate category; these guarantees do not apply to it.

## Practice

```sh
make build/05_pointers
./build/05_pointers
```

After `swap`: `a=20, b=10, view=20`. Then, using `fixed`, `b` is changed to 30, and `redirect` directs `p` to `b`, resulting in `redirected=30`.

1. Implement `try_increment(int *value)`: Reject `NULL` and `INT_MAX`, otherwise increment the value. Return `bool`.
2. In the example, replace the body of `swap` with the exchange of local pointers. Explain why the calling side noticed nothing.
3. Find two different lifetimes in the pair "local pointer to an object in dynamic memory".

<details>
<summary>Self-check</summary>

`try_increment` first checks the pointer, then the value, and then modifies the object. A local pointer variable can disappear when the function exits, while the allocated block continues to exist until `free`. The reverse situation is also possible: the pointer variable still exists, but the object at its address has already been freed.

</details>

**Further reading:** Chapter 2, *Swapping Values*, *Pointer*, *const*.
