# 18. Project: A Number Utility with a Dynamic Array

[Previous](17-callbacks-qualifiers.md) · [Course](../README.md) · [Next](19-threads-atomics.md)

**Goal:** Explain how the whole program works, then extend it without breaking its memory or interface contracts. Use the working implementation as a reference; do the exercises yourself in `src`.

## The task and interface

The command-line utility takes decimal integers, sorts them, and prints the count, minimum, maximum, and sorted sequence. It needs at least one argument. On invalid input or a resource failure, the program returns a failure status and frees its memory. An argument can contain surrounding whitespace but not trailing junk. This version reads from `argv`; adding file input is the final exercise.

```sh
make build/18_numbers
./build/18_numbers 3 -2 3 10 0
```

```text
count=5 min=-2 max=10
-2 0 3 3 10
```

`argv` is an array of pointers to strings supplied by the environment. The program borrows the strings; it must not free them as if it had allocated them. `argc` includes the first element, which usually names the program, so the input starts at index 1.

## Modules and contracts

| File | Responsibility |
|---|---|
| [parse.h](../src/project/parse.h), [parse.c](../src/project/parse.c) | Checked conversion to `int`. A failure leaves the output parameter unchanged. |
| [intvec.h](../src/project/intvec.h), [intvec.c](../src/project/intvec.c) | Own, grow, and free the dynamic array. |
| [main.c](../src/project/main.c) | Handle arguments, coordinate the operations, report errors, sort, print, and clean up. |
| [test_project.c](../src/project/test_project.c) | Test parsing boundaries and verify that growth preserves the data. |

```mermaid
flowchart TD
    A["argv: borrowed strings"] --> P["parse_int"]
    P -->|"valid int"| V["intvec_push"]
    V --> H["data: owned heap allocation"]
    V --> S["qsort and output"]
    P -->|"error"| C["Clean up resources"]
    V -->|"error"| C
    S --> C
    C --> D["intvec_destroy: free and reset to empty"]
```

## Dynamic array invariants

`IntVec` has members `data`, `len`, and `cap`. All of these conditions must hold at once:

- `len <= cap`, and the elements in `[0, len)` are initialized.
- `cap == 0` if and only if `data == NULL`.
- A live allocation holds `cap` elements. Its size calculation did not overflow.
- One owner is responsible for freeing the allocation. The contract forbids shallow copies of the owning struct.
- Callers don’t retain element pointers across operations that can grow the array.

When `len == cap`, the capacity approximately doubles, subject to range checks. Geometric growth gives amortized O(1) append cost in the usual copying cost model, even though a particular append can cost O(n). That is an average over a long sequence, not a latency guarantee for each call. The code checks both the capacity doubling and the multiplication by the element size before performing them. It stores the result of `realloc` in a temporary pointer and updates the struct only on success. A failure therefore leaves the old state intact.

`intvec_destroy` calls `free`, then restores the empty state by assigning `(IntVec){0}`. This interface allows a repeated destroy. It does not make previously borrowed pointers safe or fix copies of the owning struct.

The interface requires a non-null pointer to a correctly initialized array. This **precondition** is written in the header. Not every function has to accept arbitrarily corrupted state. Similarly, `parse_int` requires a valid NUL-terminated string and a pointer to the output object.

### Trace an append and a failed parse

On a typical platform, the first successful `intvec_push` allocates space for four elements and stores one: `len = 1`, `cap = 4`. The next three appends do not allocate. On the fifth, `len == cap`, so the function first asks for space for eight elements. On success it retains the first four, stores the fifth in `data[4]`, and only then sets the length to 5. If the allocator fails, the function returns an error with the old `data`, `len = 4`, and `cap = 4`. The caller can destroy the array the same way it would after success.

For arguments `3 -2 bad`, failure occurs earlier, in `parse_int`. The program neither sorts nor prints the values; `cleanup` frees the array and keeps the failure status. An output error after sorting, on the other hand, can happen **after** part of the result has been written. Freeing memory and returning a failure status do not undo that output. Don’t promise all-or-nothing output unless the interface implements it.

## Checks and their limits

```sh
make check
make check-sanitize
```

The C unit tests cover empty, invalid, and out-of-range input, `INT_MIN` and `INT_MAX`, preserving the output parameter on failure, a thousand appends across several growth boundaries, verifying each element, repeated destruction, and reuse. The command-line checks are intended to cover sorting, duplicates, negative values, and invalid arguments. The invalid-argument case enters the cleanup path, but checking the exit status alone does not detect memory leaks. If the Python runner is missing, the C tests can still be built and run directly.

The current tests do not force allocation failures. You can inspect those paths in the code, but that is not the same as testing them. The checks also do not cover real I/O errors or every platform ABI. An allocator wrapper that can deliberately fail would let you test whether the previous array really survives.

## Extend the project

1. Add `intvec_reserve` and test that increasing capacity preserves the values. Do not change `len` in this function.
2. Read one integer per line from a file. Choose either a documented line length limit or a dynamic buffer. Distinguish EOF, a read error, an overlong line, and an invalid number. Close the stream on every path.
3. Add an overflow-checked sum. Test both the upper and lower bounds. Do not evaluate the signed sum before checking the range.
4. To practice the API and ABI aspects, hide the array behind an opaque type. Compare explicit initialization with a pair of create and destroy functions.

<details>
<summary>Self-check</summary>

You should be able to explain each `sizeof`, every pointer’s lifetime, who owns each allocation, the preconditions, and every error path. Check the expected output and exit status of new cases, keep the existing checks passing, and run with sanitizers. For file input, test an empty file, a final line without a newline, an invalid line after several valid lines, and an overlong line.

</details>

**Further reading:** Effective C, chapters 6, 8, 10–11; Modern C, §§10.1, 13.1.1–13.1.2, 14.1, 15.6, 16.4. The project implementation was written for this course.
