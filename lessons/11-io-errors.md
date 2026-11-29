# 11. I/O, Parsing, and Error Handling

[Previous](10-struct-layout.md) · [Course](../README.md) · [Next](12-compilation-units.md)

**Goal:** Check library function contracts and release resources on every error path.

## Streams and ownership

A `FILE *` points to a library stream object. It holds state such as position, buffering settings, and the end-of-file and error indicators. It is not just a pointer to the file’s bytes. The function `fopen` returns a pointer or null; close a successfully opened stream with `fclose`. The runtime supplies `stdin`, `stdout`, and `stderr`. The integer file descriptor returned by POSIX `open` belongs to a different interface, not ISO C’s `FILE *`.

A Python context manager handles cleanup even if an exception is raised. In C, control flow must explicitly reach the cleanup. A shared `cleanup` label and the statement `goto cleanup` let several error paths use the same code to release resources. This is not exception handling. Functions define their own return conventions and report failures to their callers.

```mermaid
flowchart TD
    A["Acquire a resource"] --> B{"Success?"}
    B -->|"no"| F["Return an error"]
    B -->|"yes"| C["Use the resource"]
    C --> D["Release it: fclose / free"]
    D --> E["Return status"]
```

The example [11_io.c](../src/11_io.c) creates a temporary file with `tmpfile`; the library removes it when `fclose` closes the stream. After writing, check `fflush`, then use `fseek` to reposition before reading the update stream. Switching between reading and writing has rules; you cannot alternate arbitrarily without the required synchronization. Do not call `fflush(stdin)` as a portable way to clear input.

## EOF follows a read attempt

The function `fgetc` returns an **int** to represent both a character’s `unsigned char` value and the special result `EOF` on the platforms this course targets. Saving the result directly in a `char` can lose the distinction between EOF and a byte value.

Drive the loop with the result of the read: `(ch = fgetc(stream)) != EOF`. After it stops, check `ferror(stream)`: an EOF result can mean either the end of input or a read error. The function `feof` reports an end already detected; it does not predict the next read. A loop such as `while (!feof(stream))` often processes data one time too many.

For lines, `fgets` reads a bounded fragment and keeps the newline if it fits. If there is no newline, you may have a line that is too long or a final line without a newline. The interface must decide how to handle those cases. The functions `fread` and `fwrite` return the number of complete elements read or written; check for short reads and writes. Even `fclose` can report a failure to write buffered data.

## Parse rather than converting silently

The function `atoi` does not reliably distinguish a valid zero from junk or an out-of-range value. Instead, [parse.c](../src/project/parse.c) uses `strtol` with base 10:

1. Set `errno = 0` before calling.
2. Check `end == text` to detect that no conversion took place.
3. Check for `ERANGE` and whether the `long` fits within `INT_MIN…INT_MAX`.
4. Skip allowed trailing whitespace and require the terminating NUL.
5. Write the output only after every check succeeds.

The variable `errno` is not a universal success indicator. Check it next to the call according to that function’s contract; a function can leave it unchanged. Use `perror` only when the failure is actually reported through `errno`. Other interfaces may return an error code directly.

### A number is not the whole input

Suppose `value` is 123 before each call. With `parse_int(" +0 ", &value)`, a digit is read and the remainder is whitespace, so the function writes 0. With `"12x"`, the library finds the number 12, but `end` points to the `x`. The parser rejects the whole argument and `value` stays 123. On a whitespace-only string, there is no conversion: `end` equals the original pointer, not the end of the whitespace. That is why the first check does not compare the number with zero. The range checks also serve different purposes: `ERANGE` applies to `long`, while the bounds `INT_MIN…INT_MAX` protect the final conversion to `int`.

Reading from a file requires another step: decide whether you have a **complete record**, such as a full line, before giving it to the parser. The beginning of a long line can look like a valid number. Parsing that fragment successfully does not make the whole line valid. If input stops because of a stream error, do not treat it as normal end-of-file.

## Practice

```sh
make build/11_io build/18_numbers
./build/11_io
./build/18_numbers 3 -2 10
./build/18_numbers 12x
```

The first example prints `lines=2, eof=1`. For `12x`, the number utility writes a diagnostic to `stderr` and exits with a failure status. Lesson 18 walks through the full program.

1. Predict how the parser handles `"0"`, `""`, `"  -42  "`, `"1 2"`, and a very long number.
2. Explain why `assert(fclose(stream) == 0)` is not a safe way to close a file you must close.
3. Design a line-reading interface that distinguishes EOF, a read error, and an overlong line.

<details>
<summary>Self-check</summary>

The parser accepts `0` and whitespace around −42. It rejects the other inputs and leaves the output parameter unchanged. With `NDEBUG`, the expression inside `assert` is not evaluated, so the stream would remain open. Call the function separately, then check its result.

</details>

**Further reading:** Effective C, chapter 8; Modern C, §§8.1.3, 8.4–8.5, 14.1–14.2, 15.6.
