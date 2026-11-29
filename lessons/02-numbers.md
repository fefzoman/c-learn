# 02. Integers, Representation, and Conversions

[Previous](01-model-and-tools.md) · [Course](../README.md) · [Next](03-expressions.md)

**Goal:** To distinguish between a mathematical number, its type, and its representation in memory; to prevent overflow before calculation.

## Size and Representation

`sizeof(char) == 1` always. However, a byte in C contains `CHAR_BIT` bits, which is not necessarily 8; the minimum is 8. `sizeof` counts these bytes. For `int`, there is a guaranteed range of at least −32767…32767, not exactly 32 bits. To get the actual boundaries, refer to `<limits.h>`: `INT_MIN`, `INT_MAX`, `UINT_MAX`. `char`, `signed char`, and `unsigned char` are three different types; whether a regular `char` is signed or not depends on the implementation.

`CHAR_BIT` is a **macro** from `<limits.h>`, not a variable or function. The preprocessor substitutes its definition before the main compilation. In a Clang installation, the header contains `#define CHAR_BIT __CHAR_BIT__`: the compiler defines `__CHAR_BIT__` for the target platform. In your program, use the standard name `CHAR_BIT`. You cannot change the system header to change the sizes of the types; these sizes are determined by the implementation.

| Designation | Meaning | Source |
|---|---|---|
| `CHAR_BIT` | Number of bits in a C byte, usually 8 | `<limits.h>` |
| `INT_MIN`, `INT_MAX` | Minimum and maximum **values** of `int`, not its size | `<limits.h>` |
| `UINT_MAX` | Maximum of `unsigned int`; its minimum is always 0 | `<limits.h>` |
| `SIZE_MAX` | Maximum of the `size_t` type, not the amount of free memory | `<stdint.h>` |
| `size_t` | Unsigned type of the result of `sizeof` and object sizes | `<stddef.h>` and some other headers, including `<stdio.h>` |
| `intmax_t`, `uintmax_t` | Types representing all values of the corresponding signed and unsigned integer types in C17; their ranges are also finite | `<stdint.h>`, also available through `<inttypes.h>` |
| `PRIdMAX` | String format fragment for decimal printing of `intmax_t` | `<inttypes.h>` |

For example, if `sizeof(int) == 4` and `CHAR_BIT == 8`, the memory occupied by a single `int` is 32 bits. This does not necessarily mean 32 bits of a positive value; you need to consider the sign and possible padding. `sizeof` answers the question about memory size, while `INT_MAX` answers the question about the upper boundary of values.

For N significant bits, an unsigned integer type represents values 0…2ᴺ−1. **Unsigned arithmetic** is performed modulo 2ᴺ: `UINT_MAX + 1U` results in 0. This "wrapping around" of the range is called **wraparound**. It is defined by the language, but it can still lead to logical errors when calculating buffer sizes.

In **two’s complement**, the N-bit pattern of a negative x is the unsigned representation of 2ᴺ + x. In an 8-bit model: 5 → `00000101`, −5 → `11111011`, range −128…127. This is an example of an 8-bit type, not a statement about the size of `int`. C23 requires a two's complement representation for signed integer types; C17 allows for other representations as well. **Signed integer overflow remains an undefined behavior in C23.**

```mermaid
flowchart LR
    A["Mathematical value: -5"] --> B["Type: signed, N bits wide"]
    B --> C["Representation: two's complement"]
    C --> D["Byte order in memory"]
```

**Byte order (endianness)** defines the arrangement of bytes in a multi-byte value; it does not change the value itself and is not related to the sign of the type. Some types may have padding bits that do not participate in the representation of the value. `<stdint.h>` provides `int32_t`, `uint64_t`, and other types of fixed width, **if the implementation supports these types**. `int_least32_t` specifies the minimum width. Use `size_t` for object sizes, and macros from `<inttypes.h>` such as `PRId32` for printing fixed-width integer types.

## The type of the expression is more important than the type of the result variable

**Integer promotions:** small integer types are typically promoted to `int`, and if their entire range does not fit, they are promoted to `unsigned int`. Then **usual arithmetic conversions** convert the operands to a common type. For example, in `-1 < 1U`, the value -1 is converted to `unsigned int`, and the comparison is false. The rule "unsigned type always wins" is too simplistic: it takes into account the rank of the types and the representability of the values.

Assigning the result to a wider type does not extend the already performed arithmetic. In the expression `long result = a * b`, the two operands `int` are first multiplied as `int`. Explicitly converting the type of one operand before multiplication can change the type of the operation, but the new type also has limits. The conversion itself does not check the range.

### Step-by-step analysis: why comparison changes meaning

In `-1 < 1U`, both operands already have a rank of `int`: on the left `int`, on the right `unsigned int`. When the ranks are the same, the signed operand is converted to unsigned. Converting -1 gives `UINT_MAX`, and now two **unsigned** values are compared: `UINT_MAX < 1U` is false. The expression `-1L < 1U` requires a new analysis: if `long` can accommodate the entire range of `unsigned int`, both operands become `long`, and the comparison is true. If it cannot, they become `unsigned long`, and the comparison is false. The same expression is not required to produce the same result on platforms with different type ranges.

To check an expression, first list the type of each operand, then perform the promotions, determine the common type of the operation, and only then consider the conversion when assigning. On a machine with a 32-bit `int` and a 64-bit `long`, for `int a = 50000, b = 50000;`, the expression `(long)(a * b)` is too late: the product no longer fits in an `int`. The expression `(long)a * b` calculates the product in `long` and gives 2500000000. Without a size constraint on `long`, this technique itself does not guarantee that the result will fit.

Before the signed addition `a + b`, check: if `b > 0`, then `a <= INT_MAX - b`; if `b < 0`, then `a >= INT_MIN - b`. It's too late to check for overflow after the signed result has been calculated. In [02_integers.c](../src/02_integers.c), this is done by `add_int`. For now, read `*out` as a record of the result through a pointer – this mechanism will be covered in lesson 05.

## Operations Familiar from Python

Integer division in C rounds towards zero: `-7 / 3 == -2`, `-7 % 3 == -1`. Python's `//` rounds down. Division by zero is undefined behavior; `INT_MIN / -1` is also invalid if the result cannot be represented as an `int`.

For bit masks, use unsigned types: `|` sets bits, `&` can clear bits with a mask, `^` toggles bits, `~` inverts bits. The number of bits to shift must be non-negative and less than the width of the left operand after integer promotion. Shifting signed values has additional restrictions; avoid them for portable bit manipulation.

`float`, `double`, `long double` are finite, approximate models of floating-point numbers. On typical IEEE 754 platforms, Python's `float` is close to C's `double`, but ISO C does not require a single representation everywhere. The decimal `0.1` is usually not represented exactly in binary. For measurements, specify an acceptable absolute or relative error; there is no universal tolerance. On IEEE 754 platforms, NaN (Not a Number) is not equal to itself. Boundaries and precision are described in `<float.h>`, and functions for classifying values are in `<math.h>`.

## Practice and Exercises

```sh
make build/02_integers
./build/02_integers
```

Predict `unsigned wrap=0`, `sum=42`, rejection of `INT_MAX + 1`, and the result of a negative division. The last digits of floating-point numbers depend on the implementation.

1. Add a check in `src/exercises` for multiplication of non-negative sizes: first, compare with `SIZE_MAX / element_size`, then perform the operation. Handle the case of a zero element size separately.
2. Predict the value of `size_t n = 0; size_t last = n - 1;`. Is there an element in an empty array with that index?
3. Extend the `add_int` checks to include the cases `INT_MIN + (-1)`, `INT_MIN + 1`, and `INT_MAX + 0`.

<details>
<summary>Self-check</summary>

After assigning to `last`, the result is `SIZE_MAX`: even if a specific implementation allows calculating `n - 1` as a signed -1, the conversion to `size_t` gives the maximum value of that type. This number does not become a valid index; first, you need to check that the array is not empty. In the three addition checks, the results are: rejection, `INT_MIN + 1`, and `INT_MAX`. Before dividing by `element_size`, you need to exclude zero. When allocating memory, it is generally more reasonable to explicitly reject zero sizes or return a documented empty state.

</details>

**Further reading:** Chapter 3, *Integers*, *Arithmetic Conversion*, *Floating-Point Representation*; Chapter 4, *Bitwise Operators*; Appendix, *Integer Types and Representations*.
