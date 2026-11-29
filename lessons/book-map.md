# Reading Map and Sources

[Course](../README.md) · [Glossary](glossary.md)

## What the course draws on

The [`books`](../books) directory contains two books in two formats:

- Robert C. Seacord, **Effective C, 2nd Edition**: [EPUB](<../books/Seacord Robert - Effective C, 2nd Edition - 2025.epub>), [PDF](<../books/Seacord Robert - Effective C, 2nd Edition - 2025.pdf>).
- Jens Gustedt, **Modern C, 3rd Edition**: [EPUB](<../books/Gustedt Jens - Modern C, 3rd Edition - 2025.epub>), [PDF](<../books/Gustedt Jens - Modern C, 3rd Edition - 2025.pdf>).

The course draws on selected sections about types, conversions, evaluation order, lifetimes, allocation, strings, I/O, compilation, effective type, diagnostics, qualifiers, and threading. The reading map was prepared from the EPUB contents and the relevant sections, not a page-by-page review of both books. The PDFs are an alternative; page numbers can vary by file or reader.

The lessons and practice programs were written for this course. They connect the core C concepts in an order that makes sense for someone coming from Python. Selected book sections fill gaps or deepen the explanations and exercises. Section titles below match the books so you can find them easily.

## Readings by lesson

The *Effective C* column lists chapter numbers and selected section titles. The *Modern C* column uses section numbers from the third edition. These are starting points for further reading, not prerequisites.

| Lesson | Effective C, 2nd Edition | Modern C, 3rd Edition |
|---|---|---|
| [01: The C model](01-model-and-tools.md) | 1: *Compiling and Running a Program*, *Portability* | 1.2; 5.1 *The abstract state machine* |
| [02: Numbers](02-numbers.md) | 3: *Integers*, *Arithmetic Conversion*, *Floating-Point Representation*; 4: *Bitwise Operators* | 4.2; 5.4; 5.7 *Binary representations*; 8.2 |
| [03: Expressions](03-expressions.md) | 4: *Order of Evaluation*; 5: *Control Flow* | 3; 4.6; 7.1; 19.2 *Sequencing* |
| [04: Objects](04-objects-addresses.md) | 2: *Entities*; 4: *sizeof Operator*; 8: *Endian* | 5.1.3; 12.1 *A uniform memory model* |
| [05: Pointers](05-pointers.md) | 2: *Swapping Values*, *Pointer*, *const* | 11.1 *Pointer operations*, including *Pointer validity* |
| [06: Arrays](06-arrays.md) | 2: *Array*; 4: *Pointer Arithmetic* | 6.1; 11.3 *Pointers and arrays* |
| [07: Lifetime](07-lifetime.md) | 2: *Scope*, *Storage Duration*; 6: *The Heap and Memory Managers* | 13.2 *Storage duration, lifetime, and visibility*; 13.5 |
| [08: Allocation](08-allocation.md) | 6: *Memory Management*, *Memory States* | 13.1.1–13.1.2: array resizing and allocation consistency |
| [09: Strings](09-strings.md) | 7: *Characters and Strings* | 6.1.5; 8.5; 14.3–14.5: extended character sets, UTF encodings, and conversions |
| [10: Structs](10-struct-layout.md) | 2: *Structure*, *Union*, *Alignment*; 6: *Flexible Array Members* | 5.5; 5.6.4; 6.3–6.4; 12.2; 12.7; 13.1.3 |
| [11: I/O](11-io-errors.md) | 8: *Input/Output* | 8.1.3; 8.4–8.5; 14.1–14.2; 15.6 *Error checking and cleanup* |
| [12: Compilation](12-compilation-units.md) | 9: *Preprocessor*; 10: *Structuring a Simple Program* | 2.2–2.3; 8.1.1; 10.1–10.2; 17.1 |
| [13: The linker and the ABI](13-linker-abi.md) | 10: *Opaque Types*, *Executables*, *Linkage*, *Building the Code* | 10.1; 13.2–13.3. The lesson also uses a platform ABI specification and a measurement exercise. |
| [14: Undefined behavior](14-undefined-behavior.md) | 1: *Implementation-Defined*, *Unspecified*, *Undefined Behavior*; 4, 6 | 12.4–12.7: pointer conversions, effective type, and alignment; 15.1 |
| [15: Diagnostics](15-debugging.md) | 11: *Assertions*, *Static Analysis*, *Dynamic Analysis*, *AddressSanitizer* | 8.8; 15; 16.4 *Measurement and inspection* |
| [16: C23](16-c23.md) | Appendix: *The Fifth Edition of the C Standard (C23)* | 5.6.5; 5.7.7; 8.2; 18.2–18.3; appendices B–C |
| [17: Callbacks](17-callbacks-qualifiers.md) | 2: *Type Qualifiers* | 11.4 *Function pointers*; 16.1–16.4; 18.1.5–18.1.6 |
| [18: Project](18-project.md) | 6, 8, 10–11 | 10.1; 13.1.1–13.1.2; 14.1; 15.6 |
| [19: Threads](19-threads-atomics.md) | Chapter 2 mentions thread storage duration; see *Modern C* for threading. | 19.2; 20 *Threads*; 21 *Atomic access and memory consistency* |

### Advanced lessons

| Lesson | Effective C, 2nd Edition | Modern C, 3rd Edition |
|---|---|---|
| [20: Numerics and the process environment](20-runtime-numerics.md) | 3: *Floating-Point Representation*; appendix: *IEEE Floating-Point Support* | §§5.3.1, 8.3, 8.6–8.8 |
| [21: Stream formats](21-stream-formats.md) | 7: *Character Conversion*; 8: *Stream Orientation*, *Reading Formatted Text Streams*, *Reading from and Writing to Binary Streams* | §§14.2–14.6 |
| [22: Variadic interfaces and type selection](22-generic-interfaces.md) | 9: *Macro Replacement*, *Type-Generic Macros*, *Predefined Macros* | §§17.2–17.5, 18.1.4, 18.1.7, 18.2–18.4 |
| [23: Additional storage techniques](23-storage-extensions.md) | 2: *Variably Modified Types*; 6: *Memory Management*, *Other Dynamically Allocated Storage*; appendix: *Enumeration Types* | §§5.6.5, 5.7.7, 6.1, 13.1, 18.3; appendices B–C |
| [24: Nonlocal jumps, signals, and synchronization](24-control-concurrency.md) | — | §§19.5–19.6, 20.2–20.7, 21.1–21.4 |
| [25: Style, components, and tools](25-engineering.md) | 10: *Coupling and Cohesion*; 11: *Static Analysis*, *Dynamic Analysis* | chapters 9–10, §§16.1–16.4 |
| [26: Recursive descent](26-recursive-descent.md) | — | §§19.1–19.4 |
| [27: Thread lifecycle and memory consistency](27-thread-lifecycle.md) | — | §§20.3, 20.6–20.7, 21.1–21.4 |

## Why the course goes beyond the core topics

| Additional concept | Why it matters | Where to find it |
|---|---|---|
| Abstract machine, implementation-defined behavior, and unspecified behavior | Separate C’s rules from a one-off observation of generated code. | 01, 14 |
| Integer promotions, arithmetic conversions, and overflow checks | Avoid calculating the wrong index or allocation size. | 02, 08, 16 |
| Floating point, rounding, bit operations, and byte order | Understand number representations and read real binary data. | 02, 04 |
| Lvalues, pass-by-value, pointers to pointers, and const | Explain how C updates data and output parameters without a misleading analogy to Python references. | 03–05 |
| Sequencing and short-circuit evaluation | Avoid undefined behavior even before working with allocated memory. | 03, 14 |
| Scope, storage duration, and linkage | Separate name visibility, object lifetime, and identity across translation units. | 07, 12–13 |
| Ownership, borrowing, failure conditions, and pointer invalidation after realloc | Make malloc and free usable in real interfaces. | 08, 18 |
| Strings, capacity, NUL, UTF-8, and locale | Explain common bounds errors and unexpected length calculations. | 09, 11 |
| Padding, equality, and serialization | Explain why the size of a struct does not define a portable file format. | 10, 13 |
| Initialization, typedef, compound literals, tagged unions, and flexible arrays | Represent alternatives and variable-sized data. | 10, 18 |
| I/O stream state, EOF, errno, parsing, and cleanup | Handle data and errors from outside the program. | 11, 18 |
| Header guards, macros, static inline, and opaque types | Build maintainable interfaces across translation units. | 12–13 |
| Effective type and aliasing | Explain why a valid address and size alone do not make an access valid. | 14; see *Modern C* §12.6 |
| Debuggers, assertions, sanitizers, and regression tests | Investigate failures and check fixes. | 15, 18 |
| Function pointers and context | Implement callbacks and use library interfaces. | 17 |
| Restrict, measurement, and algorithmic complexity | Relate correctness and performance without guessing what gets optimized. | 17–18 |
| Threads, atomics, data races, and happens-before | Show why volatile or an ordinary shared pointer does not synchronize threads. | 19; see *Modern C* chapters 20–21 |

## A short reading path

After lessons 04–08, read the listed sections in chapters 2 and 6 of *Effective C*. After lesson 14, read *Modern C* §§12.4–12.7 for why valid bytes don’t necessarily permit access through a particular type. For the project, start with chapter 10 of *Effective C* and §§10.1, 13.1.2, and 15.6 of *Modern C*. Read chapters 20–21 of *Modern C* before experimenting with memory orders.

The course does not cover the details of embedded systems and device registers, SIMD, implementation of a full Unicode library or allocator, memory reclamation in lock-free data structures, or the CPython extension interface.

## Additional primary sources

- [WG14 N3096](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3096.pdf): A public working draft of C23 for checking precise rules and looking up standard library functions. It is not the final published ISO edition.
- [Clang C language support](https://clang.llvm.org/c_status.html): Compiler language support. Check SDK headers and library support separately.
- [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html), [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html), and [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html): Official options, limitations, and supported checks.
- [Arm AAPCS64](https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst): An example of a concrete ABI’s rules for layout and function calls, not a universal ABI for C.

The executable examples were checked locally on arm64 macOS with Apple Clang 21. That does not cover all C implementations. Measure addresses, sizes, padding, and assembly on your machine rather than memorizing them as properties of the language.
