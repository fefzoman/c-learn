# 25. Style, Component Boundaries, and Performance Diagnostics

[Previous](24-control-concurrency.md) · [Course](../README.md) · [Next](26-recursive-descent.md)

When you add a source of numbers to the [project from lesson 18](18-project.md), don’t start by asking which file should contain the new code. Ask what must stay unchanged. The answer tells you where the boundary belongs and what to test.

## Style serves the interface

Names should answer the reader’s questions. In `parse_int(const char *text, int *out)`, the names suggest what the parameters do, but only the contract tells you what happens on failure. Read the [parser header](../src/project/parse.h) for accepted input, the success indicator, and the output object. Don’t repeat the implementation in a comment; document what the caller needs to know. Consistent indentation and braces make control paths easier to compare. Distinguish `count` from `bytes`, and name flags so they read like conditions. Use a common prefix for a component’s public functions. Keep user-facing messages separate from library contracts and return statuses.

**Cohesion** asks whether a component’s operations serve one purpose. **Coupling** asks how much other components must know about its details. The [dynamic array](../src/project/intvec.h) manages capacity; the parser does not need to know how it grows. If adding file input changes the growth algorithm, check whether implementation details have leaked to callers. At the other extreme, a layer whose only job is to rename a function adds coupling without a contract of its own.

**Practice:** Draw the path from file line to number to array to report. Name the owner of each resource and decide where to report an invalid line number. The file reader knows the line number, the parser handles one line, and the container stores the value. The container does not need to print errors, and the parser does not need to close the file.

## Static analysis: confirm the path to an error

[Lesson 15](15-debugging.md) examines an actual execution. See which path the [Clang Static Analyzer](https://clang.llvm.org/docs/ClangStaticAnalyzer.html) finds without running the program:

~~~sh
clang --analyze -std=c17 -Xanalyzer -analyzer-output=text src/unsafe/use_after_free.c
clang --analyze -std=c17 -Xanalyzer -analyzer-output=text src/project/main.c src/project/parse.c src/project/intvec.c
~~~

In the first report, find the allocation, deallocation, and later access. Setting one alias to null does not fix a use-after-free. Correct the access order in a copy of the file and check again. The second command analyzes translation units separately unless configured otherwise; no warnings do not prove that a contract across modules is correct. In a real build, give the analyzer the same macro definitions and include paths as the compiler. Static analysis identifies a possible path, a sanitizer reports a path the program actually took, and a test specifies expected behavior.

## Profiling: find where the time goes

A sampling profiler observes the program at different points in execution and estimates the fraction of samples attributed to each function. It tells you **where** time went, not **how much faster** one version is. To answer that, compare elapsed times across repeated runs on the same input. Verify that the result is the same first. Don’t measure per-iteration printing when you want to compare computation.

Save the example as `src/exercises/profile.c`. It traverses the same array by rows and by columns. Separate functions and a checksum make the profiles easier to compare. The size and number of repetitions are fixed for a reproducible exercise.

~~~c
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SIDE = 2048, REPEATS = 128 };
static unsigned data[SIDE][SIDE];

static uint64_t row_sum(void)
{
    uint64_t sum = 0;
    for (size_t row = 0; row < SIDE; ++row) {
        for (size_t col = 0; col < SIDE; ++col) {
            sum += data[row][col];
        }
    }
    return sum;
}

static uint64_t col_sum(void)
{
    uint64_t sum = 0;
    for (size_t col = 0; col < SIDE; ++col) {
        for (size_t row = 0; row < SIDE; ++row) {
            sum += data[row][col];
        }
    }
    return sum;
}

int main(int argc, char **argv)
{
    if (argc != 2 ||
        (strcmp(argv[1], "row") != 0 && strcmp(argv[1], "col") != 0)) {
        return EXIT_FAILURE;
    }
    uint64_t (*sum)(void) = strcmp(argv[1], "row") == 0 ? row_sum : col_sum;
    uint64_t total = 0;
    for (unsigned i = 0; i < REPEATS; ++i) {
        data[0][0] = i;
        data[SIDE - 1][SIDE - 1] = 1;
        total += sum();
    }
    printf("%" PRIu64 "\n", total);
    return total == UINT64_C(8256) ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Changing the data between traversals and using the sum make it harder for the compiler to discard the computation as unused. The compiler may still restructure the loops. Compare results and elapsed times:

~~~sh
cc -std=c17 -O2 -g src/exercises/profile.c -o build/profile
time ./build/profile row
time ./build/profile col
~~~

On Linux, use [perf](https://man7.org/linux/man-pages/man1/perf-record.1.html) to record samples for one traversal and open the report:

~~~sh
perf record -o build/col.perf -- ./build/profile col
perf report --stdio -i build/col.perf
~~~

The perf tool needs kernel support and permission to collect samples. On macOS with full Xcode, open Instruments → Time Profiler, run `build/profile` with argument `col`, and expand the [call tree](https://developer.apple.com/documentation/Xcode/analyzing-cpu-profiles-with-call-tree-views). If function symbols are missing, check for debug information; the optimizer may also have inlined some functions. Look for `col_sum` or its contribution to the caller. Compare with `row`: in a C array, elements of a row are adjacent, while adjacent elements of a column are separated by a full row. That explains a possible difference, not a promised speedup on every platform.

Suppose the traversal accounts for 80% of samples in the column run and 90% in the row run. That does not make row traversal slower: 90% of a short run can be much less than 80% of a long one. First compare checksums and elapsed times for several runs of each version. Then use the profile to explain where the time went. Inspect the generated code if necessary, because the compiler may have reordered operations or inlined a function. If the difference is within measurement variation, the measurements do not show a speedup.

## What `inline` changes at link time

In [lesson 12](12-compilation-units.md), a header with `static inline` gave each translation unit its own function. If an interface needs **one external function** with one address, remove `static` but provide one external definition. Otherwise, a call that is not inlined or an expression that takes the function’s address can leave an unresolved external symbol.

Save the next three files under `src/exercises/`. Start with the header `score.h`:

~~~c
#ifndef COURSE_SCORE_H
#define COURSE_SCORE_H

inline unsigned score(unsigned x) { return x + 1U; }

#endif
~~~

In `score.c`, include the same body and declare the function with `extern`. This makes the definition external in **this** translation unit:

~~~c
#include "score.h"

extern unsigned score(unsigned x);
~~~

In `score_main.c`, call the function both ways:

~~~c
#include "score.h"
#include <stdlib.h>

int main(void)
{
    unsigned (*apply)(unsigned) = score;
    return score(4) == 5 && apply(10) == 11 ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

~~~sh
cc -std=c17 -O0 -c src/exercises/score.c -o build/score.o
cc -std=c17 -O0 -c src/exercises/score_main.c -o build/score_main.o
nm build/score.o build/score_main.o
cc build/score_main.o build/score.o -o build/score
./build/score
~~~

Expect the first object to define the external symbol and, in this build, the second object to reference it. Try linking only the second object at `-O0`: a normal Clang or GCC build will report a missing symbol. Optimization may hide the problem, but it does not remove the ISO C requirement for one external definition. Don’t move `extern` to the shared header, either: this could create several definitions. The body of an `inline` definition with external linkage must not declare modifiable static or thread-local objects or refer to names with internal linkage. If you do not need an inline definition, a declaration in the `.h` file and an ordinary definition in the `.c` file are simpler.

## What `[[reproducible]]` and `[[unsequenced]]` promise

These are C23 **function type** attributes and appear here after the parameter list. The first promises that immediately repeating a call won’t change its result or observable state, and it restricts observable writes. The second also restricts mutable internal static or thread-local state and requires that reads meet additional independence rules. These contracts can let an optimizer reuse results or rearrange calls where the program cannot tell the difference. The compiler does not check the contracts automatically, and the attributes do not make a function thread-safe.

Save this as `src/exercises/function_attrs.c` and build with `cc -std=c23 src/exercises/function_attrs.c -o build/function_attrs`. Conditional compilation lets you check the results even when the compiler does not yet implement the attributes.

~~~c
#include <stdio.h>
#include <stdlib.h>

#if __has_c_attribute(unsequenced)
#define UNSEQUENCED [[unsequenced]]
#else
#define UNSEQUENCED
#endif

#if __has_c_attribute(reproducible)
#define REPRODUCIBLE [[reproducible]]
#else
#define REPRODUCIBLE
#endif

static unsigned next_value(unsigned x) UNSEQUENCED
{
    return x + 1U;
}

static unsigned constant_cached(void) REPRODUCIBLE
{
    static unsigned cache;
    if (cache == 0) {
        cache = 42;
    }
    return cache;
}

int main(void)
{
    printf("unsequenced=%ld reproducible=%ld\n",
           (long)__has_c_attribute(unsequenced),
           (long)__has_c_attribute(reproducible));
    return next_value(41) == 42 && constant_cached() == 42 &&
           constant_cached() == 42 ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Compare the functions. The first depends only on its argument. The second, in this single-threaded example, caches a constant in private mutable storage. The cache does not satisfy the stricter `unsequenced` contract. Replacing it with a visible call counter, printing, or `return ++cache;` would also violate `reproducible`. Don’t run those variants with the attribute applied. A zero in the report means that the example checked only the version without that attribute. Identical assembly does not disprove a contract; the compiler is not required to take advantage of it.

**Further reading:** Modern C, chapters 9–10 and §§16.1–16.4; Effective C, chapters 10–11, *Coupling and Cohesion*, *Static Analysis*, and *Dynamic Analysis*. **Language rules:** [WG14 N3096 draft, §§6.7.4 and 6.7.12.7](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3096.pdf).
