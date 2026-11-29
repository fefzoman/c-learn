# 20. Numerical Functions, Time, and the Process Environment

[Previous](19-threads-atomics.md) · [Course](../README.md) · [Next](21-stream-formats.md)

The utility from [lesson 18](18-project.md) could report its start time and read a setting from the environment without changing its numeric parser. Reporting a date, timing an operation, and setting a rounding mode are three different contracts.

## Time and process settings

| Task | Interface | What to check |
|---|---|---|
| Calendar timestamp | `time(NULL)`, `gmtime`, `strftime` | The function `time` can return `(time_t)-1`, `gmtime` can return NULL, and `strftime` can return 0. A later conversion can overwrite the result of `gmtime`. |
| Calendar timestamp with fractional seconds | `timespec_get(&ts, TIME_UTC)` (ISO C11) | Success returns `TIME_UTC`. This clock is not monotonic. |
| Elapsed time | `clock_gettime(CLOCK_MONOTONIC, &ts)` (POSIX) | Check both measurements and use both `tv_sec` and `tv_nsec`. Calendar time can jump. |
| CPU time consumed | `clock()` and `CLOCKS_PER_SEC` | Check for `(clock_t)-1`. CPU time is not the same as time spent waiting. |

The function `localtime` uses the local time zone. Use `gmtime` for a UTC report. To find the difference between two `time_t` values in seconds, use `difftime` rather than assuming how `time_t` is represented.

The call `getenv("REPORT_LABEL")` returns NULL if the variable is absent. An empty string is a distinct value. The library owns the string: don’t modify it or pass it to `free`. If you need the value after the environment changes, copy it. Parse numbers from the environment as strictly as you parse [program arguments](11-io-errors.md). Never use an environment value as the format string.

A return from `main` or a call to `exit` runs handlers registered successfully with `atexit` in reverse order, then the library flushes open streams. If a write failure must affect the exit status, check it explicitly before termination. The function `quick_exit` runs only `at_quick_exit` handlers and does not promise ordinary stream cleanup; `_Exit` runs neither set of handlers. The function `abort` terminates abnormally; it is not a cleanup path.

## Computation and rounding

The function `hypot(x, y)` computes vector length without the unnecessary intermediate overflow or underflow that can occur with `sqrt(x*x + y*y)`. The function `fma(a, b, c)` computes a product and sum with one rounding. Check domain and range errors according to the function contract and `math_errhandling`. An implementation can signal errors through `errno`, floating-point exceptions, or both. The functions `sqrtf`, `sqrt`, and `sqrtl` operate on different types. The header `<tgmath.h>` selects based on argument types.

The type `double complex` from `<complex.h>` stores real and imaginary parts. The macro `I` represents the imaginary unit. For instance, `(3 + 4*I) * (3 - 4*I)` gives 25, and `cabs` computes the magnitude. Not all C17 implementations support complex arithmetic; check it separately from real arithmetic.

The function `round` rounds halfway cases away from zero regardless of the current rounding mode; `nearbyint` obeys the current mode. Before changing it with `fesetround`, get the old mode with `fegetround` and restore it afterward. Check the results of these calls. If your code relies on a dynamic mode, check that the compiler supports `#pragma STDC FENV_ACCESS ON`, and avoid optimization options that assume a fixed mode.

### Why the formula and the library function can disagree

On a typical platform with binary IEEE 754 `double`, `1e200` is finite but its square is not. In `sqrt(x*x + y*y)` with `x = y = 1e200`, the overflow happens **before** the call to `sqrt`, even though a length near `1.4e200` fits. The function `hypot(x, y)` is designed for this situation. One stable approach divides the components by the largest absolute component, computes the length at the new scale, and scales the result back. The library function also handles special values and boundary cases, so use it instead of copying only that formula.

### Practice

Save the example as `src/exercises/runtime.c` and build with `cc -std=c17 src/exercises/runtime.c -lm -o build/runtime`. The regular `make` creates the `build` directory. This example needs an implementation with complex arithmetic, the `FE_DOWNWARD` mode, and support for the pragma.

~~~c
#include <assert.h>
#include <complex.h>
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#pragma STDC FENV_ACCESS ON

static void done(void)
{
    puts("done");
}

int main(void)
{
    if (atexit(done) != 0) {
        return EXIT_FAILURE;
    }

    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return EXIT_FAILURE;
    }
    const struct tm *utc = gmtime(&now);
    char stamp[32];
    if (utc == NULL ||
        strftime(stamp, sizeof stamp, "%Y-%m-%dT%H:%M:%SZ", utc) == 0) {
        return EXIT_FAILURE;
    }
    const char *label = getenv("REPORT_LABEL");
    printf("%s %s\n", stamp, label == NULL ? "(unset)" : label);

    assert(hypot(3.0, 4.0) == 5.0);
    assert(cabs(3.0 + 4.0 * I) == 5.0);
    int previous = fegetround();
    if (previous < 0 || fesetround(FE_DOWNWARD) != 0) {
        return EXIT_FAILURE;
    }
    double rounded = nearbyint(1.75);
    if (fesetround(previous) != 0) {
        return EXIT_FAILURE;
    }
    printf("nearbyint=%g round=%g\n", rounded, round(1.75));
    return rounded == 1.0 && round(1.75) == 2.0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Run the example with `REPORT_LABEL` unset, set to an empty string, and set to a nonempty value. Only the first case prints `(unset)`. After `nearbyint=1 round=2`, expect `done`. To measure duration, use the approach in [lesson 25](25-engineering.md), not the difference between the printed UTC timestamps.

**Further reading:** Modern C, §§5.3.1, 8.3, 8.6–8.8; Effective C, chapter 3, *Floating-Point Representation*, and the appendix, *IEEE Floating-Point Support*.
