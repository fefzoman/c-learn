# 26. Recursive Descent: Parsing Nested Groups

[Previous](25-engineering.md) · [Course](../README.md) · [Next](27-thread-lifecycle.md)

The string `[x[][xx]]` contains three groups. Counting opening and closing brackets won’t tell you whether a closing bracket is in the wrong place. The parser needs to know **which group it’s reading** and where to resume after a nested group.

## Turning grammar rules into functions

This format allows no whitespace or other characters. The grammar describes a valid input:

~~~text
input = group, end of string
group = "[", { "x" | group }, "]"
~~~

In this notation, braces mean zero or more repetitions, and the quoted square brackets are literal input characters. [26_groups.c](../src/26_groups.c) implements `group` as a function. Its cursor, `*at`, always points to the first unread byte of the string. On success, the function leaves it **after** the closing bracket. On failure, it leaves it at the offending byte or the terminating NUL.

Trace `[x[]]`: the outer call consumes `[` and `x`, and the second `[` starts a recursive call. The inner call consumes `[]` and returns with the cursor at the final `]`. The outer call closes its group. Only the caller checks that there is nothing left in the string. Without that last check, the parser would accept `[][]` incorrectly.

## Progress and errors

Each successful iteration advances the cursor. An ordinary character takes one byte and a nested group at least two. Error paths return immediately and never read past NUL. The parser enforces its depth limit of 32 **before** reading another group, so stack use doesn’t depend on the length of an untrusted argument. It counts a group only when it closes and never prints a partial result.

For `[[]`, the inner call closes one group and leaves the cursor on the NUL at index 3. The outer call still expects its closing `]`, so it reports an error there. A nonzero count reflects partial progress, not acceptance of the input. For valid input, the parser consumes each byte once, so time grows with input length. The number of active calls depends on maximum nesting depth, not the total number of groups. Many sibling groups can make the string long without making the recursion deep.

The parser reports the error position and status through normal returns. Each function can handle its own cleanup without the constraints of `setjmp` from [lesson 24](24-control-concurrency.md). To respond to a signal, check a flag in normal code between parser steps and return a distinct cancellation status. Do not jump out of the signal handler.

~~~sh
make build/26_groups
test "$(./build/26_groups '[x[][xx]]')" = 'groups=3'
! ./build/26_groups '[[]'
! ./build/26_groups '[?]'
! ./build/26_groups '[][]'
~~~

`test` checks the program’s output. The `!` reverses the exit status to check that a case fails as expected. Predict the reported positions: for `[[]`, byte 3 (end of input); for `[?]`, byte 1; and for `[][]`, byte 2 (trailing input). Try 32 and 33 nested pairs. The first input succeeds; the second is rejected at the opening bracket at index 32. Don’t raise the limit without estimating stack use. If the format requires arbitrary nesting, use an explicit stack and check allocation failures.

**Further reading:** Modern C, §§19.1–19.4. This lesson uses its own compact grammar rather than the program in the book.
