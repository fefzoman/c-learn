# 14. Undefined Behavior, Effective Type, and Aliasing

[Previous](13-linker-abi.md) · [Course](../README.md) · [Next](15-debugging.md)

**Goal:** Identify the rule a program violates before trying to explain a particular crash or the contents of memory.

## What the language guarantees

| Category | Meaning | Example |
|---|---|---|
| Defined behavior | The language sets requirements for the result. | Unsigned addition wraps modulo the size of the range. |
| Implementation-defined behavior | The implementation chooses an option and documents its choice. | Whether plain `char` is signed. |
| Unspecified behavior | Several options are allowed, and the choice need not be documented. | Evaluation order of independent function arguments. |
| Undefined behavior (UB) | The standard imposes no requirements on the behavior. | Signed overflow or dereferencing a pointer past an array. |
| Constraint violation | Translation requires a diagnostic. | Invalid operand types or conflicting declarations in the same translation unit. |

Undefined behavior is not an exception that the runtime must catch. The program might crash, print plausible output, or lose a branch during optimization. “It works with `-O0`” does not prove correctness.

A compiler can assume that a correct program has no UB. For example, it may simplify the signed comparison `x + 1 > x` to true: when `x == INT_MAX`, the original expression already has undefined behavior. Prevent overflow before evaluating the operation, or use checked arithmetic.

## Conditions for valid access

```mermaid
flowchart TD
    A["Expression involving a pointer"] --> B{"Is the object still alive?"}
    B -->|"yes"| C{"Are bounds and alignment satisfied?"}
    C -->|"yes"| D{"Is the access type allowed?"}
    D -->|"yes"| E{"Are the value and operation valid?"}
    E -->|"yes"| F["All checked conditions are met"]
```

Common cases of UB include reading after `free`, using a returned pointer to a local variable after its lifetime ends, dereferencing a null or one-past pointer, modifying a string literal or an object defined with `const`, passing the wrong argument type for a `printf` specifier, and making unsequenced modifications to one scalar object. An uninitialized automatic scalar is not a source of valid “random” numbers.

## Effective type and aliasing

**Aliasing** means accessing the same storage through different expressions or pointers. That is not inherently a problem: two `int *` values can point to the same `int`. An object’s **effective type** determines which lvalue types you can use to access its stored value.

For an object with a declared type, the declaration determines its effective type. Storage returned by `malloc` has no declared type, so stores and copies matter. For example, writing through an `int *` establishes `int` for that access and subsequent reads covered by the rule. Copying from a typed object with `memcpy` carries over its effective type for the subsequent accesses covered by the rule. A pointer cast alone does not create an object of a new type.

Allowed access types include compatible types, corresponding qualified types, corresponding signed and unsigned types, certain aggregate or union types, and character types. Casting the address of an `int` to `float *` and reading `*p` as a floating-point value is a common violation. Sufficient size and alignment do not make it valid. The compiler can use these **strict aliasing** rules to optimize.

Inspecting the object representation through an `unsigned char *` is allowed. The function `memcpy` can copy bytes without an unaligned access through a pointer to another type. But arbitrary bytes copied into a `double` need not form a valid representation. In [14_representation.c](../src/14_representation.c), bytes from a valid double are copied back into another `double`, so the example does not depend on knowing the layout of IEEE 754 bits.

Accessing network packet bytes through an arbitrary pointer type can violate alignment, effective type, and size requirements at the same time. Check the input length and reconstruct the values explicitly. A cast converts an expression; it does not validate data.

### Equal size does not grant equal access

Compare two cases. An object declared as `int n` does not change type after `(float *)&n`. Even if the address meets both types’ alignment requirements, reading through a `float *` violates the access rule. In contrast, storage from `malloc(sizeof(int))` has no declared type. If allocation succeeds and you store `*p = 42` through `int *p`, a later read through an `int *` uses the effective type established by the store. That does not let you read the same bytes as a `float`.

For the numeric value 42.0, convert the **value**: `float x = (float)n;` when `n == 42`. For the representation bytes, read them through an `unsigned char *`. These solve different problems; neither requires treating an `int` object as a `float` object.

## Practice and exercises

```sh
make build/14_representation
./build/14_representation
```

Expect `round trip=1.25`. The byte-by-byte output depends on the implementation. The next lesson runs intentionally faulty programs separately.

1. Classify `UINT_MAX + 1U`, the signedness of `char`, the order of two independent arguments, and dereferencing after `free`.
2. Why doesn’t `p != NULL` protect against use-after-free?
3. Why doesn’t `memcpy` turn an in-memory struct into a portable serialized format?

<details>
<summary>Self-check</summary>

The categories are defined behavior, implementation-defined behavior, unspecified order, and undefined behavior. A pointer can be invalid without being null: the object’s lifetime may have ended. The function `memcpy` copies bytes but does not define type widths, byte order, padding, or an external format.

</details>

**Further reading:** Effective C, chapter 1, *Portability*, and chapters 2, 4, and 6; Modern C, §§12.4–12.7, 15.1, 19.2. Modern C expands on effective type in detail.
