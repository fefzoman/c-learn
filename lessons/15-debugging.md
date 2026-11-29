# 15. Debuggers, Sanitizers, and Tests

[Previous](14-undefined-behavior.md) · [Course](../README.md) · [Next](16-c23.md)

**Goal:** Follow a diagnostic to the broken contract, then verify a fix.

## Choose the right tool

Compiler warnings catch some problems during translation. **Static analysis** examines execution paths without running the program normally; it can report false positives or miss problems. **Dynamic analysis** sees only the paths actually executed. Tests define scenarios you can check, and a **debugger** lets you inspect a specific execution.

In C, `assert(condition)` checks a programmer-defined invariant and can terminate the process with `abort`. If `NDEBUG` is defined, the expression is not evaluated. Don’t put required work such as allocating memory, doing I/O, or updating a counter inside `assert`. User input and expected resource failures need ordinary error handling. Use `_Static_assert` in C17 or `static_assert` in C23 for a compile-time condition.

The example [15_assertions.c](../src/15_assertions.c) finds a maximum, rejects empty input separately, and checks the result. It calls the function **before the assertion**, so disabling assertions does not skip the calculation.

Rejecting an empty input is part of the example’s public contract, not a reason to abort: any build can receive empty input. In a demonstration with a known answer, an assertion can instead check an assumption made by the author. For a regression test that must run even with `-DNDEBUG`, see `CHECK` in [test_project.c](../src/project/test_project.c). It runs independently of `assert`. Choose the tool according to what caused the failure and who needs to handle it.

## Sanitizers

A **sanitizer** inserts checks that run when the program runs. **AddressSanitizer (ASan)** detects errors such as out-of-bounds accesses and use-after-free. **UndefinedBehaviorSanitizer (UBSan)** checks selected kinds of undefined behavior, including signed overflow and some alignment errors. Neither verifies every ISO C rule. A clean report does not prove there is no UB: uninitialized reads and type-rule violations can go undetected. Leak detection depends on the platform and runtime settings. See [ASan](https://clang.llvm.org/docs/AddressSanitizer.html) and [UBSan](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html) for options and supported checks.

```sh
make check
make check-sanitize
make ub
```

The check targets need the repository’s Python runner. The final command is independent and **only builds** the intentionally faulty programs. Run those examples one at a time:

```sh
./build/ub_bounds
./build/ub_lifetime
./build/ub_overflow
```

| Example | Violation | What to look for |
|---|---|---|
| [out_of_bounds.c](../src/unsafe/out_of_bounds.c) | Reads index 2 from an allocation for two `int` elements. | ASan `heap-buffer-overflow` |
| [use_after_free.c](../src/unsafe/use_after_free.c) | Uses a pointer copy after the owner frees the block. | ASan `heap-use-after-free` |
| [signed_overflow.c](../src/unsafe/signed_overflow.c) | `INT_MAX + 1` | UBSan `signed integer overflow` |

A nonzero exit status is expected. Addresses and stack traces vary by environment. The files are marked as deliberate UB examples and are excluded from the regular build and `check`. Do not interpret their observed behavior as something C guarantees.

```mermaid
flowchart LR
    A["Sanitizer report"] --> B["First invalid operation"]
    B --> C["Allocation, deallocation, index, or type"]
    C --> D["Fix the contract"]
    D --> E["Add a regression test and run again"]
```

## Inspect a stack frame in a debugger

LLDB is usually available on macOS. After `make build/07_lifetime`, start it with `lldb ./build/07_lifetime` and run these debugger commands:

```text
breakpoint set --name visit
run
frame variable
thread backtrace
next
continue
quit
```

On Linux, the corresponding GDB session starts with `gdb ./build/07_lifetime`, then `break visit`, `run`, `info locals`, `backtrace`, `next`, `continue`, and `quit`. The operating system may require permission to debug. An optimized build can make some local variables unavailable or remove them altogether. That does not mean the source ran incorrectly.

## Exercises

1. For each UB report, find the faulty line and, where applicable, where the memory was allocated or freed.
2. Make corrected copies in `src/exercises`. For the bounds error, find a valid index. For the lifetime error, move the access before `free`. For overflow, use a checked operation.
3. Add a regression test that would catch the original defect. Test both a normal build and a sanitizer build.

<details>
<summary>Self-check</summary>

Assigning `owner = NULL` does not fix other copies of the pointer. Check bounds before access. UBSan can detect overflow in a test, but production code must prevent the invalid computation in the first place. A passing test covers that scenario, not every possible input.

</details>

**Further reading:** Effective C, chapter 11; Modern C, §§8.8, 15.1–15.6, 16.4.
