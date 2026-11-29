# 23. Runtime Sizes, Alignment, and C23 Additions

[Previous](22-generic-interfaces.md) · [Course](../README.md) · [Next](24-control-concurrency.md)

You might not know the width of a rectangular table until the program starts. Where the elements live is a separate question. A type with a runtime size does not require you to put the array itself on the stack.

## Size as part of the type

Declaring `int a[rows][cols]` with runtime dimensions creates a variable-length array (VLA). The dimensions must be positive when evaluated. Unlike `malloc`, a large automatic VLA does not give you a failure result you can check. Don’t declare one directly from untrusted input. C17 implementations can omit support for variably modified types (`__STDC_NO_VLA__`). C23 requires variably modified types but still permits implementations to omit automatic VLAs.

In the example, the memory is dynamically allocated. The expression `int (*matrix)[cols]` declares a pointer to a row whose width is known **at runtime**. The type determines the stride of `matrix[r][c]` without a separate array of pointers. Check the products before evaluating the type or allocating memory. Save this as `src/exercises/rows.c` and build it with `cc -std=c17 src/exercises/rows.c -o build/rows` on an implementation that supports these types.

~~~c
#include <stdint.h>
#include <stdlib.h>

static int check_matrix(size_t rows, size_t cols)
{
    if (rows < 2 || cols < 2 || cols > SIZE_MAX / sizeof(int) ||
        rows > SIZE_MAX / (cols * sizeof(int))) {
        return 0;
    }
    int (*matrix)[cols] = malloc(rows * sizeof *matrix);
    if (matrix == NULL) {
        return 0;
    }
    matrix[0][1] = 17;
    matrix[1][0] = 42;
    int ok = sizeof *matrix == cols * sizeof(int) &&
             matrix[0][1] == 17 && matrix[1][0] == 42;
    free(matrix);
    return ok;
}

int main(void)
{
    return check_matrix(2, 3) && !check_matrix(2, 0) &&
           !check_matrix(2, SIZE_MAX) ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

On a C17 implementation without variably modified types, allocate a flat array and index it with `row * cols + col` after the same size and bounds checks. The function `alloca` is not ISO C. Its allocation usually lasts until the function returns and is not released with `free`; stack exhaustion gives no portable recovery path. It is not a substitute for checked dynamic allocation.

With `rows = 2` and `cols = 3`, you need six elements. The expression `matrix + 1` skips the first row, so `matrix[1][0]` is at offset 3 from the start of the block. The flat version finds the same element at `1 * 3 + 0`. An `int **` would represent a different layout: evaluating `matrix[1]` would read a row **pointer**, and the block of six `int` elements contains no such pointer. The size in the pointer type determines the stride; the allocation method determines the storage lifetime.

## Matching allocation and deallocation

| Interface | When to use it | Important contract |
|---|---|---|
| `aligned_alloc(alignment, bytes)` (ISO C11) | A type or device requires stricter alignment. | Use a supported alignment and a size that is a multiple of it. Check for NULL. Use ordinary `free` to release it. |
| `reallocarray(p, count, size)` (POSIX.1-2024, not ISO C) | Allocate or resize an array with a checked size product. | For nonzero sizes, failure leaves the old block alive. Use a temporary pointer as in [lesson 08](08-allocation.md). Check that your target provides the declaration and function. |
| `free_sized(p, bytes)` (C23) | You know the original request size for `malloc`, `calloc`, or `realloc`. | Pass the exact requested size, not the used length or the allocator’s actual block size. If you cannot establish that value, use `free`. |
| `free_aligned_sized(p, alignment, bytes)` (C23) | You know the original arguments to `aligned_alloc`. | Pass both exact values. Do not mix the two sized-deallocation functions. |

Save this as `src/exercises/aligned.c` and build with `cc -std=c17 src/exercises/aligned.c -o build/aligned` on a platform that supports 64-byte alignment. The example requests 128 bytes for 65 bytes of data. For a size from input, check the addition before rounding up. Pass 128, not 65, to `free_aligned_sized`.

~~~c
#include <stdlib.h>
#include <string.h>

int main(void)
{
    enum { ALIGNMENT = 64, CAPACITY = 128, USED = 65 };
    unsigned char *bytes = aligned_alloc(ALIGNMENT, CAPACITY);
    if (bytes == NULL) {
        return EXIT_FAILURE;
    }
    memset(bytes, 1, USED);
    int ok = bytes[USED - 1] == 1;
    free(bytes);
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

On a platform with `uintptr_t` and a conventional linear address representation, also check the remainder when dividing the address representation by 64.

## An enum with a fixed underlying type

In C23, `enum Kind : unsigned char { KIND_DATA = 1, KIND_END = 2 };` specifies the underlying type explicitly. Try it in a separate build:

~~~c
#include <stdlib.h>

enum Kind : unsigned char { KIND_DATA = 1, KIND_END = 2 };
static_assert(sizeof(enum Kind) == sizeof(unsigned char));

int main(void)
{
    enum Kind valid = KIND_DATA;
    unsigned char input = 3;
    return valid == KIND_DATA && input != KIND_DATA && input != KIND_END
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Save this as `src/exercises/kind.c` and build it with `cc -std=c23 src/exercises/kind.c -o build/kind`. Check values read from a file against the allowed tags and define the wire format separately, as in [lesson 21](21-stream-formats.md). A fixed underlying type does not validate enum values or specify the ABI of an entire struct.

Try the smaller features from [lesson 16](16-c23.md) one at a time: build `auto width = 9U` alongside `typeof_unqual(width) copy = width`, then use `constexpr unsigned bits = 9` as the width of `unsigned _BitInt(bits)`. Check `stdc_count_ones(0x81U)` from `<stdbit.h>` separately (expect 2). Try bringing a file into an array initializer with `#embed` and compare the array size with the file size. Also see whether the compiler warns about ignoring a result marked `[[nodiscard]]`; no warning does not make the contract optional. The syntax can work even when the SDK lacks `<stdbit.h>` and sized deallocation. Don’t make these probes requirements for the main build.

**Further reading:** Effective C, chapters 2 and 6 and the C23 appendix; Modern C, §§5.6.5, 5.7.7, 6.1, 13.1, 18.3, and appendices B–C. **Specification:** [POSIX reallocarray](https://pubs.opengroup.org/onlinepubs/9799919799/functions/reallocarray.html).
