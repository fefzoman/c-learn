# 06. Arrays, Array Decay, and Pointer Arithmetic

[Previous](05-pointers.md) · [Course](../README.md) · [Next](07-lifetime.md)

**Goal:** To pass a sequence as a pointer and length, while respecting boundaries and the correct step between elements.

## An Array is an Object

`int values[3] = {10, 20, 30}` creates a single array of three consecutive `int` elements. This is not a Python `list`: there is no automatic growth, hidden length, references to arbitrary Python objects, or index checking when accessing.

In most expressions, an array is converted to a pointer to the first element – this is **array decay**. The type and size of the array itself do not "permanently change"; the conversion only occurs in the specific expression. There are a few exceptions: the `sizeof` operator, the operand of unary `&`, and string literals when initializing an array of characters. Also, in C23, there are contexts where the `typeof` operator is used to define a type, in which case this conversion does not occur.

| Expression for `int values[3]` | Type or Meaning |
|---|---|
| `values` in a function call | `int *`, pointer to the first element |
| `&values[0]` | `int *` |
| `&values` | `int (*)[3]`, pointer to the entire array |
| `sizeof values` | `3 * sizeof(int)` bytes |
| `sizeof values / sizeof values[0]` | 3, as long as `values` is actually an array |

```mermaid
flowchart LR
    P["int *p = values"] --> A["values[0]: 10"]
    A --- B["values[1]: 20"]
    B --- C["values[2]: 30"]
    C --- E["One past the last element: boundary only"]
```

## Function Parameters and Length

In the declaration of a parameter, the notation `int a[3]` is **adjusted to a pointer type**. The function does not receive a copy of the array and does not know its length. `sizeof a` inside such a function would give the size of the pointer. This modification of the parameter declaration is a separate rule related to array conversion when calling the function.

A convenient contract: `sum(const int *values, size_t count)`. The caller guarantees that `count` initialized elements are available, and the function promises not to write through the pointer. `const` does not check the boundaries. In our example, the caller also guarantees that intermediate sums fit in `int`. For an empty sequence, it is permissible to use `NULL, 0` if the function does not dereference the null pointer or perform arithmetic on it.

For `int values[3] = {10, 20, 30};`, the call `sum(values + 1, 2)` accesses the tail and adds 20 and 30. The call `sum(values + 1, 3)` does not necessarily cause a compiler error: the argument types are the same, but when the function reads the third element, it dereferences the pointer one past the last element. If you write `const int values[static 3]` in the parameter, this is a guarantee from the caller that at least three elements will be provided, rather than a check or passing of the length. For variable-sized slices, including empty ones, the "pointer + length" contract is more convenient.

## Arithmetic Has Boundaries

`p + 1` advances the pointer by one element of the type it points to. `a[i]` is defined through `*(a + i)`. You can obtain a **one-past pointer** to indicate the end of the range, but you cannot dereference it. Creating a pointer even further violates the rules, even before reading.

Subtracting pointers is allowed for elements of the same array and its final boundary; the result is a number of elements of type `ptrdiff_t`, if the difference is representable. The format is `%td`. For a standard loop, compare the positions of the pointers within a single array. Comparing pointers to independent, allocated blocks using `<` or `>` does not define a portable memory order.

`int matrix[2][3]` is an array of two arrays of 3 `int`s. After conversion, the type is `int (*)[3]`, **not `int **`**. The stride between rows is `3 * sizeof(int)`. Do not iterate over the entire nested array using a pointer to the first row element, exceeding the boundaries of this subarray: use two indices or a pointer to a row of the desired type.

## Practice

[06_arrays.c](../src/06_arrays.c):

```sh
make build/06_arrays
./build/06_arrays
```

Expected length: 3, sum: 60, distance between pointers: 3, `matrix[1][2]=6`. The size in bytes depends on the implementation.

1. Implement a maximum-finding function with an output parameter and handling for empty arrays.
2. Draw a Mermaid diagram for `int (*row)[3]`: what does `row + 1` point to?
3. Explain why `sizeof(p) / sizeof(p[0])` does not calculate the length of the allocated block.

<details>
<summary>Self-check</summary>

A pointer does not store the length. `row + 1` points to the next array of three `int`, not the next `int`. An empty set has no maximum; the value `0` as an error indicator would be ambiguous. A working interface for such a search is in lesson 15.

</details>

**Further reading:** Chapter 2, *Arrays*; Chapter 4, *sizeof Operator*, *Pointer Arithmetic*.
