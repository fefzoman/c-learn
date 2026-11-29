# 04. Objects, Addresses, and `sizeof`

[Previous](03-expressions.md) · [Course](../README.md) · [Next](05-pointers.md)

**Goal:** To distinguish between an object, its value, its address, and the memory allocated for the pointer itself.

## What is an object?

An **object** in C is a region of memory that holds data, which can represent values. This is not necessarily an object with methods: a variable of type `int`, an array, and a single element of an array are all objects. A function has a type, but it is not an object. An **identifier** is a name in the source code, and a **value** is the current content of the object, interpreted according to its type.

The declaration `unsigned int value = 0x1234U` creates an object with a declared type and an initial value. `&value` obtains a pointer to it. On a typical platform, an **address** can be represented as a position in the virtual address space of the process. This is not a physical address of RAM, nor is it a permanent identifier or a key that can be saved to disk.

In CPython, `id(obj)` is related to the details of object identity implementation; this does not mean that a C pointer is equivalent to a Python number with an identifier. C defines the rules for the types of objects that can be referenced by a pointer, as well as the allowed operations and the lifetime of the object.

```mermaid
flowchart LR
    P["Variable pointer: its own storage"] -->|"stores a pointer"| V["Variable value: unsigned int"]
    AP["&pointer: address of pointer"] --> P
    AV["&value: address of value"] --> V
```

A pointer variable has its own address, size, and lifetime. The size of `pointer` need not equal the size of the object `*pointer`. On a common 64-bit platform, a pointer to an object often occupies eight bytes, while an `int` occupies four; the ISO C standard does not specify these numbers and does not guarantee the same size for all types of pointers.

## `sizeof` and Object Representation

`sizeof expression` or `sizeof(type)` returns the number of bytes as a `size_t`. For an ordinary fixed-size type, the operand is not evaluated: `sizeof(n++)` does not increment `n`. The compiler may issue a warning about a side effect that will not be executed. **The exception is for some variable-sized types**, particularly arrays of variable length (VLA), where determining the size may require calculations at runtime. The main course uses arrays of fixed size and explicit dynamic memory allocation.

In a practical file, `CHAR_BIT` from `<limits.h>` shows the number of bits in a single C byte. When `CHAR_BIT == 8`, the result of `sizeof value == 4` means that the object occupies 32 bits of memory. The `CHAR_BIT` itself does not define the size of an `int` or a pointer. The differences between `CHAR_BIT`, `INT_MAX`, and `size_t` are explained in [lesson 02 table](02-numbers.md).

`sizeof` is not a request for "how much memory is left at this address." For a pointer from `malloc`, the operator returns the size of the pointer, while the size of the allocated block must be stored separately. `sizeof(void)` and `sizeof(function)` are not valid, portable ISO C constructs, although they are sometimes used as compiler extensions.

The **object representation** can be read using `unsigned char *`. This is a special language feature for working with bytes. In [04_addresses.c](../src/04_addresses.c), this reads exactly `sizeof value` bytes; it does not change the original type of `value`.

To print a pointer to an object, use `%p` and `(void *)pointer`. The format of the address is implementation-dependent; addresses may change between runs. Printing the number `0x1234U` byte by byte on a typical little-endian machine will start with `34 12`, while on a big-endian machine, the order will be reversed. Any padding bytes carry no useful numerical information.

### One object, different expression values

In the code snippet `unsigned int value = 0x1234U; unsigned int *p = &value;`, the expression `&p` refers to the variable `p`, while `p` stores the address of `value`. The assignment `*p = 1U` modifies the value of `value`; however, `p` itself remains unchanged. Conversely, `p = NULL` only modifies the pointer: `value` still equals 1. After this assignment, `sizeof *p` remains equal to `sizeof(unsigned int)`, because the operand of this fixed type is not evaluated. It would be incorrect to read `*p` in this case. This allows us to distinguish between an expression that uses only the **type**, and an expression that refers to an **object**.

## Practice

```sh
make build/04_addresses
./build/04_addresses
```

Find the address of the original object, the value of the pointer, and the address of the pointer itself in the output. The first two should refer to the same object. You don't need to predict specific addresses.

1. Replace the value type with `unsigned long`, changing the format `%u` to `%lu`. Compare the size of the object and the size of the pointer.
2. Temporarily replace `sizeof n` with `sizeof(n++)`. Check that `n` remains 5, and read any warning message that appears.
3. Explain why the saved address cannot be used after restarting the program.

<details>
<summary>Self-check</summary>

`sizeof *pointer` changes along with the type of object to which the pointer points. `sizeof pointer` is determined by the type of the pointer and the platform. An address makes sense in the context of a running object and the current execution; after restarting, there is no previous object, nor any guarantee of the previous address allocation.

</details>

**Further reading:** Chapter 2, *Entities*, *Pointer*; Chapter 4, *sizeof Operator*; Chapter 8, *Endian*.
