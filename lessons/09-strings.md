# 09. Strings, Buffers, and UTF-8

[Previous](08-allocation.md) · [Course](../README.md) · [Next](10-struct-layout.md)

**Goal:** Keep four things separate: a pointer, a buffer’s capacity, a string’s byte length, and the number of Unicode characters.

## A string is a convention about data

C has no built-in type like Python’s `str`. A **C string** is a sequence of `char` ending at its first `\0`, the **NUL terminator**. NUL occupies storage but does not count toward `strlen`. A pointer to the beginning of the sequence says nothing about its capacity. Before passing it to `strlen`, make sure there is a NUL within the available array.

The declaration `char word[] = "cat"` creates a writable four-byte array. In contrast, `const char *literal = "cat"` creates a pointer to a string literal with static storage duration. A C string literal’s array type does not include `const`, but trying to modify the literal is undefined behavior. Using `const char *` makes the intended access explicit.

```mermaid
flowchart LR
    A["buffer[0]: c"] --- B["buffer[1]: a"]
    B --- C["buffer[2]: t"]
    C --- D["buffer[3]: NUL"]
    L["strlen = 3"] -.-> C
    S["sizeof buffer = 4"] -.-> D
```

The declaration `char s[3] = "cat"` is valid in C, but there is no room for the terminator. It is a three-character array, **not a C string**. Neither `strlen(s)` nor a `%s` conversion can look for a NUL beyond the array. For arbitrary binary data, pass a pointer and an explicit length; a zero byte is just another value.

## Library contracts

The function `strlen` scans for NUL, so its cost grows with the length. Do not call it on a buffer unless you know it contains a terminator. It cannot tell you the buffer’s capacity. The function `strcmp` compares strings, while `p == q` compares pointers. Don’t rely on identical string literals having either the same or different addresses: the implementation may merge them.

The call `snprintf(dst, capacity, ...)` limits the write and terminates the result when capacity is positive and no encoding error occurs. It returns the number of characters it would have written, excluding NUL, or a negative value on an encoding error. Check `written < 0` first, then `(size_t)written >= capacity`. The second check detects a result that did not fit. Using `snprintf` does not remove the need to check its return value.

The function `strncpy` is not a generally safe replacement for `strcpy`. If the source is long, the destination may have no terminator; if it is short, the function pads the remaining space with zeros. The function `memcpy` copies a specified number of bytes and requires nonoverlapping ranges. The function `memmove` allows overlap. Both require valid lengths and live objects.

### A truncated result can still be a valid C string

Suppose you have `char dst[4]` and call `snprintf(dst, sizeof dst, "%s", "hello")`. The buffer contains `h`, `e`, `l`, and NUL. The call to `strlen(dst)` returns 3, while `snprintf` returns 5. Neither read nor write went out of bounds, but the result is incomplete. If it was meant to be a filename, don’t open a file using the truncated name. Compare the return value with the **capacity**, not with `strlen(dst)`, to detect truncation. Truncating at a byte boundary may also split a UTF-8 character: NUL terminates a C string but does not make it valid UTF-8.

## Unicode and locale

One Unicode **code point** can take several bytes in UTF-8, while a visible character, or **grapheme**, can contain several code points. The function `strlen` counts bytes before NUL, not letters. Python’s `len(str)` counts code points, which need not match the number of visible characters either.

In C17, `u8"Привет"` is a UTF-8 literal with 12 bytes of text plus a terminating NUL. An ordinary string without the prefix depends on the execution character encoding. In C23, a UTF-8 literal has `char8_t` elements, so don’t carry C17 declarations unchanged into every C23 character interface.

Functions from `<ctype.h>`, such as `toupper` and `isspace`, accept `EOF` or a value representable as `unsigned char`. For a byte stored in a `char`, use `(unsigned char)c`. Applying `toupper` byte by byte is not Unicode case conversion; that requires a Unicode-aware algorithm or library. Some character-handling functions also depend on the current locale.

## Practice

Run [09_strings.c](../src/09_strings.c):

```sh
make build/09_strings
./build/09_strings
```

Expect `word=bat`, length 3, capacity 4, `bat:42`, `UTF-8 bytes=12`, and `overlap=aabc`.

1. Shrink `output` to four bytes. Check that the code detects truncation.
2. Copy a string into a buffer supplied by the caller. Document whether the buffer changes when there is not enough room.
3. Explain why removing the last byte of the text in a UTF-8 string can corrupt it.

<details>
<summary>Self-check</summary>

The result `bat:42` needs seven bytes including NUL. To leave the buffer unchanged on failure, check the source length and capacity before copying. Removing a byte can split a multibyte sequence; even removing a full code point does not always remove one grapheme.

</details>

**Further reading:** Effective C, chapter 7; Modern C, §§6.1.5, 8.5, 14.3–14.5.
