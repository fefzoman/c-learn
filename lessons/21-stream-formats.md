# 21. Stream Formats: Text, Character Conversion, and Binary Data

[Previous](20-runtime-numerics.md) · [Course](../README.md) · [Next](22-generic-interfaces.md)

[Lesson 11](11-io-errors.md) covers who owns a stream. Here you also need to decide what counts as a record. A line of text, a multibyte character, and a four-byte field each need a different reading strategy.

## Formatted input and stream orientation

The call `fscanf(fp, "%15s", word)` is suitable for one token stored in `char word[16]`. The width limits the characters read, and NUL needs one more slot. A return of `1` means one assignment, `0` means a matching failure, and `EOF` means input failure, including end of file, before the first conversion. With several conversions, check for exactly the assignment count you expect. A width limit does not check that the whole token fit: the remainder stays in the stream. Don’t use the numeric conversion `%d` where untrusted input could be out of range; an unrepresentable result does not produce a reliable error status. To accept or reject a record as a whole, use `fgets` and explicit parsing as in lesson 11.

Text or binary mode is chosen when you open a stream. Orientation is a separate property: it determines whether you can use byte or wide-character I/O. A newly opened stream has no orientation. The first applicable call, such as `fgets` or `fgetws`, sets it; you can also set it first with `fwide` from `<wchar.h>`. A negative result means byte-oriented, a positive result means wide-oriented, and zero means unoriented. Don’t mix byte and wide-character operations on one stream.

Save the example as `src/exercises/token.c` and build it with `cc -std=c17 src/exercises/token.c -o build/token`. Try `alpha beta`, empty input, and a token longer than 15 characters. The example reads **a token prefix**, not a complete record. For the long token it prints the first 15 characters.

~~~c
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

int main(void)
{
    char word[16];
    if (fwide(stdin, -1) >= 0) {
        return EXIT_FAILURE;
    }
    int n = fscanf(stdin, "%15s", word);
    if (n == EOF) {
        return ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS;
    }
    return n == 1 && puts(word) != EOF ? EXIT_SUCCESS : EXIT_FAILURE;
}
~~~

## When a multibyte character spans two chunks

The function `mbrtowc` interprets input under the current `LC_CTYPE`, which is not necessarily UTF-8. Select the locale before converting: `setlocale(LC_CTYPE, "")` uses environment settings, and you must check for NULL. Do not change the locale mid-decode. A format that must always be UTF-8 needs a UTF-8 decoder or a confirmed UTF-8 locale. Keep a separate `mbstate_t` for each data stream. After `(size_t)-2`, supply only new bytes. After `(size_t)-1`, reject the input and do not continue with the old state. If the input ends before a character is complete, that is an error, not a valid end of text.

Save the example as `src/exercises/decode.c`, build with `cc -std=c17 src/exercises/decode.c -o build/decode`, and run with an installed UTF-8 locale. The command `locale -a` lists the available names.

~~~c
#include <locale.h>
#include <stdlib.h>
#include <wchar.h>

int main(void)
{
    if (setlocale(LC_CTYPE, "") == NULL) {
        return EXIT_FAILURE;
    }

    mbstate_t state = {0};
    wchar_t ch;
    if (mbrtowc(&ch, "\xD0", 1, &state) != (size_t)-2 ||
        mbrtowc(&ch, "\xAF", 1, &state) != 1 || ch != L'Я' ||
        !mbsinit(&state)) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
~~~

The Cyrillic character “Я” arrived in two chunks. Replace the second byte with ASCII `A`: that produces an invalid UTF-8 sequence. In a general decoding loop, a positive result gives the number of bytes consumed from the current chunk. Zero means the function decoded NUL, whose encoding is one byte.

If the first chunk ends in `D0`, the decoder has saved it without producing a character. The next call should receive only `AF`. If you feed `D0 AF` again, the decoder sees `D0` where it expects a continuation byte. If the stream ends immediately after `D0`, the bytes were successfully read, but the text is still incomplete. End of input and completion of the current character are separate results.

## A binary field with fixed byte order

The [example](../src/21_binary.c) writes a `uint32_t` as four octets, most significant first. The format assigns a meaning to each byte, so it does not depend on host byte order. Convert to `uint32_t` **before** shifting to give the result enough range. The example checks its assumption of eight bits per byte. Use `"rb"` or `"wb"` for a named file; the example uses a temporary binary stream rather than overwriting a user’s files.

Notice `fread(buf, 1, sizeof buf, fp)`. It returns the number of **bytes** read instead of the number of complete four-byte elements. This distinguishes end of input on a record boundary from a truncated record. A stream error takes priority over EOF. The function changes the output number only after a complete read.

Suppose two bytes remain after the last complete field. A read for one four-byte element returns 0: no complete element was read. It also returns 0 when no bytes remain. Reading one-byte elements instead gives 2 and 0, so the parser can distinguish a damaged record from normal end of input.

~~~sh
make build/21_binary
./build/21_binary
~~~

The program checks the exact output bytes, reads the stored value back, verifies EOF at a record boundary, and rejects a truncated field. Try changing the byte order in the writer. The byte check should catch the bug even if a matching bug in the decoder would hide it in a round-trip test.

**Further reading:** Modern C, §§14.2–14.6; Effective C, chapters 7–8, *Character Conversion*, *Stream Orientation*, *Reading Formatted Text Streams*, and *Reading from and Writing to Binary Streams*.
