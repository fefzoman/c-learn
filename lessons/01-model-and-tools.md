# 01. The C Model and Your First Build

[Course](../README.md) · [Next: Numbers](02-numbers.md)

**Goal:** Build a program and explain what the language, compiler, and runtime each guarantee. You only need prior experience with Python.

## From Python to C

In Python, an assignment usually binds a name to an object, and the object has a type. In C, a declaration such as `int count = 3` creates an object of a particular type, and an assignment changes its value. The type determines which operations are valid, which values the object can represent, and what storage it needs. A C `int` does not automatically grow to hold a larger number.

C describes an **abstract machine**: the objects, computations, and observable behavior of a program. The compiler turns that model into instructions for the target platform. It can remove a variable, calculate a value in advance, or keep the value in a register, as long as it preserves the required behavior of a correct program. A memory diagram helps you reason about the program; it does not guarantee that every variable is physically stored where the diagram puts it.

A **hosted implementation** provides the familiar environment with `main` and the standard library. A **freestanding implementation**, such as an embedded environment, has a different set of requirements and need not start execution at `main`. This course uses hosted implementations.

```mermaid
flowchart LR
    A["C source file and headers"] --> B["Preprocessor"]
    B --> C["Compiler"]
    C --> D["Object file (.o)"]
    D --> E["Linker and libraries"]
    E --> F["Executable"]
    F --> G["Loader and runtime"]
```

This diagram folds the assembly step into the transition to an `.o` file. Lesson 12 shows each step separately. The directive `#include <stdio.h>` provides declarations for the I/O functions, while the standard library provides their implementations. Including a header is not the same as executing a Python `import`.

### What optimization must preserve

Imagine two versions of `main`. The first uses `int count = 1 + 2;` and then calls `printf("%d\n", count)`. The second goes straight to `printf("%d\n", 3)`. In the abstract machine, the first version creates an object and reads its value, but the variable itself is not visible outside the program. The compiler can remove it: what matters is the required I/O and termination behavior, not whether the machine code reserves storage named `count`. That is why a debugger may not show a local variable in an optimized build even though the program prints the correct result.

Failures can happen at three different stages. If you remove a semicolon, the compiler cannot parse the source. If you call a declared function but leave its definition out of the build, the source file can compile, but the linker cannot resolve the reference. A file-open error, by contrast, can only be detected at runtime: neither the compiler nor the linker knows which path the user will supply. Success at one stage does not guarantee success at the next.

## Practice

Open [01_intro.c](../src/01_intro.c). The signature `int main(void)` declares a function with no parameters that returns a process exit status. Zero or `EXIT_SUCCESS` means success; `EXIT_FAILURE` means failure. The exit status and the text written to standard output (`stdout`) are separate ways to report a result.

```sh
make build/01_intro
./build/01_intro
echo $?
```

The program first prints `step=0`, `step=1`, and `step=2`. The size of `int` depends on the implementation. In C17, `__STDC_VERSION__` is `201710L`. The format string for `printf` tells it to expect an `int` for `%d`, a `size_t` for `%zu`, and a `long` for `%ld`. If the argument type does not match the format specifier, the result can be **undefined behavior**, not an exception like Python’s `TypeError`.

In the Makefile, `-std=c17` selects the language version, `-Wall -Wextra -Wpedantic` enable groups of warnings, `-g` adds debug information, and `-O0` makes it easier to follow the program step by step. No set of warnings proves that a program is correct. To build this file by hand, use the same basic flags:

```sh
cc -std=c17 -Wall -Wextra -Wpedantic -O0 -g src/01_intro.c -o build/intro_manual
```

## Exercises

1. Set `count` to 0, then to 5. Predict the number of iterations before running the program.
2. Return `EXIT_FAILURE` and compare the printed text with the result of `echo $?`. Restore the original code afterward.
3. Remove the `;` after the declaration. Identify which stage reports the error and why the executable was not updated.

<details>
<summary>Self-check</summary>

With `count=0`, the loop body does not run. The exit status does not depend on what the program printed. A missing `;` produces a compiler diagnostic before linking. If you run an existing executable after a build error, you may be running an older build.

</details>

**Further reading:** Effective C, chapter 1, *Compiling and Running a Program* and *Portability*. See the [reading map](book-map.md) for more pointers into the books.
