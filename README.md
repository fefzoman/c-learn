# C for Python Developers

In Python, you can append to a list without knowing where its storage lives. In C, you decide how much memory to allocate, who owns it, and when to release it. This English-language course is for programmers who know Python and want to understand those decisions. It focuses on types, data representation, memory, function contracts, and how programs are built.

The course draws on Robert C. Seacord’s *Effective C*, 2nd edition, and Jens Gustedt’s *Modern C*, 3rd edition. Both books are available as EPUB and PDF in [books](books). The [reading map](lessons/book-map.html) points to the sections used in each lesson. You don’t need to read either book before starting.

Open the [HTML course index](README.html) locally in a browser for the chapter navigation and collapsible answer checks.

## How to use the course

Work through the lessons in order. Allow roughly 45–90 minutes per lesson and several sessions for the final project. For each worked example, write down the relevant state (types, initialized elements, owners, or ordered events) before running the demo. Try the variation without looking at the answer, then explain which rule made the outcome change. Save new practice files under `src`, for example in `src/exercises`.

Don’t just memorize the output. Ask which type an expression is evaluated in, which objects are still alive, or which event makes data visible to another thread. Then change one condition, such as an array bound, an input value, or the order of operations, and explain why the result does or doesn’t change.

The main track uses **C17**. A separate lesson covers **C23**, so you don’t need full C23 support for the other examples. The examples use the standard C library and are intended for macOS or Linux with Clang or GCC and GNU Make. The checks use Python 3. On Windows, use WSL; the course does not cover building directly with MSVC.

## Quick start

Run the commands from the repository root:

```sh
cc --version
make --version
python3 --version
make
./build/01_intro
make build/test_project
./build/test_project
```

The [Makefile](Makefile) defines the build targets. `make` builds the main examples. The `make check` target is intended to run them and check integer parsing, dynamic array growth, and command-line behavior. The C code you’ll study is all in `src`.

**Checkout note:** The Makefile references `tools/check.py`, which is not included in this checkout. The examples still build, and you can run the project’s C unit tests directly with `make build/test_project` followed by `./build/test_project`.

```sh
make build/06_arrays
./build/06_arrays
make check-sanitize
make c23
./build/c23/16_c23
./build/c23/16_checked
```

`make check-sanitize` uses AddressSanitizer and UndefinedBehaviorSanitizer in a separate build directory, `build/sanitize`. The C23 examples need compiler and header support; see [lesson 16](lessons/16-c23.html). The deliberately faulty programs are built separately with `make ub` and run manually as described in [lesson 15](lessons/15-debugging.html).

When changing build flags, use a new build directory, for example `make BUILD=build/release CFLAGS='-O2 -g' check`. Make doesn’t track flag changes as dependencies. Select a compiler with `make CC=clang`, or set `CC` to the executable name of the GCC version you installed.

## Lessons

| No. | Lesson | Practice |
|---|---|---|
| 01 | [The C model and your first build](lessons/01-model-and-tools.html) | [Introductory example](src/01_intro.c) |
| 02 | [Integers, bits, conversions, and floating point](lessons/02-numbers.html) | [Numbers](src/02_integers.c) |
| 03 | [Expressions, functions, and control flow](lessons/03-expressions.html) | [Expressions](src/03_expressions.c) |
| 04 | [Objects, addresses, and `sizeof`](lessons/04-objects-addresses.html) | [Addresses](src/04_addresses.c) |
| 05 | [Pointers, dereferencing, and `const`](lessons/05-pointers.html) | [Pointers](src/05_pointers.c) |
| 06 | [Arrays and array-to-pointer conversion](lessons/06-arrays.html) | [Arrays](src/06_arrays.c) |
| 07 | [Scope, lifetime, the stack, and the heap](lessons/07-lifetime.html) | [Lifetime](src/07_lifetime.c) |
| 08 | [`malloc`, `free`, `realloc`, and ownership](lessons/08-allocation.html) | [Allocation](src/08_allocation.c) |
| 09 | [Strings, buffers, and UTF-8](lessons/09-strings.html) | [Strings](src/09_strings.c) |
| 10 | [Structs, alignment, enums, and unions](lessons/10-struct-layout.html) | [Data layout](src/10_layout.c) |
| 11 | [I/O, parsing, and error handling](lessons/11-io-errors.html) | [I/O](src/11_io.c), [integer parsing](src/project/parse.c) |
| 12 | [The preprocessor and translation units](lessons/12-compilation-units.html) | [Module entry point](src/modules/main.c), [implementation](src/modules/counter.c) |
| 13 | [The linker, libraries, and the ABI](lessons/13-linker-abi.html) | [ABI](src/13_abi.c), [header](src/modules/counter.h) |
| 14 | [Undefined behavior and effective type](lessons/14-undefined-behavior.html) | [Object representation](src/14_representation.c) |
| 15 | [Debuggers, sanitizers, and tests](lessons/15-debugging.html) | [Assertions](src/15_assertions.c), [deliberately faulty examples](src/unsafe) |
| 16 | [What changes in C23](lessons/16-c23.html) | [C23](src/16_c23.c), [checked arithmetic](src/16_checked.c) |
| 17 | [Callbacks, qualifiers, and performance](lessons/17-callbacks-qualifiers.html) | [Callbacks](src/17_callbacks.c) |
| 18 | [Project: A command-line tool with a dynamic array](lessons/18-project.html) | [Project](src/project/main.c), [tests](src/project/test_project.c) |
| 19 | [Threads and atomic operations](lessons/19-threads-atomics.html) | [Threads](src/19_threads.c), built with `make threads` |

Lessons 20–27 build on the main track:

| No. | Advanced lesson | Practice |
|---|---|---|
| 20 | [Numerical functions, time, and the process environment](lessons/20-runtime-numerics.html) | UTC timestamps and rounding modes |
| 21 | [Text and binary streams](lessons/21-stream-formats.html) | [Binary records](src/21_binary.c), decoding UTF-8 across chunk boundaries |
| 22 | [Variadic and generic interfaces](lessons/22-generic-interfaces.html) | Call-site logging and `_Generic` |
| 23 | [Runtime sizes and C23 additions](lessons/23-storage-extensions.html) | Dynamic matrices and fixed underlying enum types |
| 24 | [Nonlocal jumps, signals, and synchronization](lessons/24-control-concurrency.html) | [Producer and consumer](src/24_mailbox.c), release/acquire publication |
| 25 | [Style, components, and diagnostics](lessons/25-engineering.html) | Static analysis and profiling array traversal |
| 26 | [Recursive descent](lessons/26-recursive-descent.html) | [Parsing nested groups](src/26_groups.c), errors and depth limits |
| 27 | [Thread lifecycle and memory consistency](lessons/27-thread-lifecycle.html) | [Detached threads](src/27_detached.c), liveness and memory orders |

```mermaid
flowchart TD
    A["01–03: Model, types, expressions"] --> B["04–06: Objects, pointers, arrays"]
    B --> C["07–10: Lifetime, ownership, data layout"]
    C --> D["11–13: I/O, compilation, linking, ABI"]
    D --> E["14–17: Undefined behavior, tools, C23"]
    E --> F["18: Extend the project"]
    F --> G["19: Introduction to threading"]
```

## Where to find core concepts

| Concept | Lesson |
|---|---|
| Integer representation | 02 |
| Addresses and `sizeof` | 04 |
| Pointers | 05 |
| Arrays and array decay | 06 |
| Stack, stack frames, heap, and object lifetime | 07–08 |
| `malloc` and `free` | 08 |
| Structs and alignment | 10 |
| Translation units | 12 |
| The linker and ABI | 13 |
| Undefined behavior | 14–15 |

For definitions and lesson links, see the [glossary](lessons/glossary.html). For further reading and how the lessons draw on the two books, see the [reading map](lessons/book-map.html).

## How to tell you’re done

You should be able to explain why an array and a pointer can have different sizes, trace ownership and lifetime through a program, spot a multiplication that could overflow before `malloc`, distinguish a compiler error from a linker error, and fix the cause of a sanitizer report. Then extend the final project to read numbers from a file without breaking its contracts or checks.
