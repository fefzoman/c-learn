# 22. Variadic Interfaces and Type Selection

[Previous](21-stream-formats.md) · [Course](../README.md) · [Next](23-storage-extensions.md)

An ordinary function does not know the file and line where it was called. A function that accepts different sets of arguments is not automatically told their types or where the list ends, either. These two problems need different mechanisms.

## Passing the call site and the arguments

The macros `__FILE__` and `__LINE__` expand at the place where a macro is used. The identifier `__func__` is not a macro; it gives the current function’s name inside its body. The example’s `LOG(...)` passes that context and requires at least a format argument, so a call with just a format works in C17. When a named macro parameter is followed by an **optional** argument list, C23 can insert the separator conditionally: `fmt __VA_OPT__(,) __VA_ARGS__`.

A variadic function starts reading with `va_start`, gets the next argument with `va_arg` or passes the list to a function in the `vprintf` family, then calls `va_end`. The list does not carry an argument count or types. A format, a count, or another reliable protocol must supply them. In the variadic part, `float` promotes to `double` and small integers undergo integer promotions. For instance, read a passed `float` with `va_arg(ap, double)`, not as `float`. Reading an incompatible type or past the end is undefined behavior. For two independent passes, call `va_copy` **before** consuming the arguments, and use a separate `va_end` for the copy.

Save the example as `src/exercises/log.c` and build it with `cc -std=c17 src/exercises/log.c -o build/log`. The two messages should show different call-site line numbers.

~~~c
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static int log_at(const char *file, int line, const char *format, ...)
{
    if (fprintf(stderr, "%s:%d: ", file, line) < 0) {
        return 0;
    }
    va_list ap;
    va_start(ap, format);
    int written = vfprintf(stderr, format, ap);
    va_end(ap);
    return written >= 0 && fputc('\n', stderr) != EOF &&
           fflush(stderr) == 0;
}

#define LOG(...) log_at(__FILE__, __LINE__, __VA_ARGS__)

int main(void)
{
    return LOG("ready") && LOG("count=%d scale=%.1f", 3, 0.5f)
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Use a trusted format string and pass external text as an argument for `%s`. A custom variadic interface does not automatically inherit the compiler’s format diagnostics for `printf`. If the argument shapes are known in advance, prefer an array with a length or a struct.

## Choosing an implementation without evaluating an argument twice

In [lesson 16](16-c23.md), `_Generic` selects an expression at compile time. One useful pattern is to select a **function name** and then call the selected function once. Both associations can be type-checked, while the argument expression is evaluated only in the call. Omitting a `default` makes an unsupported type a compilation error instead of silently converting it.

Save this as `src/exercises/zero.c` and build with `cc -std=c17 src/exercises/zero.c -o build/zero`.

~~~c
#include <stdbool.h>
#include <stdlib.h>

static bool int_is_zero(int x) { return x == 0; }
static bool double_is_zero(double x) { return x == 0.0; }

#define IS_ZERO(expr) _Generic((expr), int: int_is_zero, \
                              double: double_is_zero)(expr)

int main(void)
{
    int i = 0;
    return IS_ZERO(i++) && i == 1 && IS_ZERO(0.0) && !IS_ZERO(0.25)
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Try a separate build with `IS_ZERO(0.0f)`. Without a `float` association, it should fail to compile. This example needs an exact zero check; it is not comparing measurements within a tolerance.

Trace the expansion of `IS_ZERO(i++)`. The expression `i++` appears twice, but the first occurrence is the controlling expression of `_Generic`. It is checked for type but not evaluated, so `int_is_zero` is selected and only the call argument increments `i`. “Not evaluated” does not mean “not checked”: if an association contains an expression that is invalid for the argument’s type, even an unselected association can prevent compilation. Choosing function names keeps the association expressions valid.

## Checking a buffer and supplying a default argument

Suppose a report needs to format an integer into a character array. Passing `sizeof(pointer)` would give the function the wrong capacity. The expression `&(array)` is a pointer to an array, whereas `&(pointer)` is a pointer to a pointer. Use that distinction to check the buffer, and select a function separately based on the numeric type so signed and unsigned values use different formats.

Save this as `src/exercises/field.c` and build it with `cc -std=c17 src/exercises/field.c -o build/field`.

~~~c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int put_int(char *out, size_t cap, int value, int width)
{
    return snprintf(out, cap, "%*d", width, value);
}

static int put_uint(char *out, size_t cap, unsigned value, int width)
{
    return snprintf(out, cap, "%*u", width, value);
}

#define CHAR_CAP(out) _Generic(&(out), char (*)[sizeof(out)]: sizeof(out))
#define FIELD_WIDTH(out, value, width) \
    _Generic((value), int: put_int, unsigned: put_uint)((out), CHAR_CAP(out), \
                                                      (value), (width))
#define FIELD_DEFAULT(out, value) FIELD_WIDTH(out, value, 0)
#define FIELD_PICK(value, width_or_default, fn, ...) fn
#define FIELD(out, ...) \
    FIELD_PICK(__VA_ARGS__, FIELD_WIDTH, FIELD_DEFAULT, unused)(out, __VA_ARGS__)

int main(void)
{
    char text[8];
    int value = -2;
    if (FIELD(text, value++) != 2 || value != -1 || strcmp(text, "-2") != 0) {
        return EXIT_FAILURE;
    }
    if (FIELD(text, 7U, 4) != 4 || strcmp(text, "   7") != 0) {
        return EXIT_FAILURE;
    }
    int n = FIELD(text, 7U, 20);
    return n >= 0 && (size_t)n >= sizeof text ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

The macro `FIELD_PICK` selects by argument count after the buffer. One argument uses width 0; two arguments use the specified width. The final `unused` keeps the `...` part nonempty in both C17 calls. Two explicitly named interfaces would be simpler if the short form were rarely used.

The macro takes a writable, fixed-size `char` array and an `int` or `unsigned` value. Try `char *p = text; FIELD(p, 7)`, `FIELD(text, 7.0)`, or a `const char` array. The compiler should reject each call. In a valid call, `value++` is evaluated once. Checking type and capacity does not guarantee the result will fit: the return contract is still the one from `snprintf`. If you only know the address and capacity at runtime, pass both explicitly to an ordinary function.

## Statement expressions and closures are different extensions

The wrapper `do { ... } while (0)` makes a statement, not a value. A GNU C statement expression such as `({ ...; result; })` yields its final expression’s value but does not create a callable object. Clang Blocks, in contrast, creates a callable object: `^(int x) { return x + offset; }` captures the ordinary local `offset` by value. These are different tools, and the next example is intentionally not ISO C.

On macOS, save this as `src/exercises/local_expr.c` and build with `clang -std=gnu17 -fblocks src/exercises/local_expr.c -o build/local_expr`. Other systems may need a separate Blocks runtime. Both results should be 42.

~~~c
#include <stdlib.h>

int main(void)
{
    int offset = 5;
    int calculated = ({
        int intermediate = 37;
        intermediate + offset;
    });
    int (^add_offset)(int) = ^(int value) { return value + offset; };
    offset = 0;
    return calculated == 42 && add_offset(37) == 42
               ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

Assigning `offset = 0` does not change the captured value. This example uses the block only while its scope is active. Don’t keep it for a later call without the copying and lifetime management the runtime requires. A C++ lambda with an explicit capture list, such as `[offset = 5](int x) { return x + offset; }`, solves the same problem but is not part of C23. The portable C alternative is a named function and a context pointer, as in [lesson 17](17-callbacks-qualifiers.md).

[Clang Blocks specification](https://clang.llvm.org/docs/BlockLanguageSpec.html) · [GCC documentation for statement expressions](https://gcc.gnu.org/onlinedocs/gcc/Statement-Exprs.html)

**Further reading:** Modern C, §§17.2–17.5, 18.1.4, 18.1.7, 18.2–18.4; Effective C, chapter 9, *Macro Replacement*, *Type-Generic Macros*, and *Predefined Macros*.
