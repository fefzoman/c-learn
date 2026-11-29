# 12. Preprocessor and Translation Units

[Previous](11-io-errors.md) · [Course](../README.md) · [Next](13-linker-abi.md)

**Goal:** Separate the interface from the implementation and understand what the compiler sees in each file.

## From Source File to Translation Unit

**Compilation unit** is a common name; ISO C uses **translation unit**. In practice, it's the source file after preprocessing: after expanding `#include` directives and macros and applying conditional compilation. Two `.c` files that include the same header file remain separate translation units.

The `#include` directive inserts the contents of the header file into the current compilation; it does not initialize the module in the same way as a Python `import`. A header file typically contains declarations and definitions of types that different `.c` files need to know. The implementation of a standard external function is placed in a single `.c` file.

```mermaid
flowchart LR
    H["counter.h: shared interface"] --> M["main.c after preprocessing"]
    H --> C["counter.c after preprocessing"]
    M --> MO["modules_main.o"]
    C --> CO["counter.o"]
    MO --> L["Linker"]
    CO --> L
    L --> E["12_modules"]
```

**Declarations** specify the name and type. **Definitions** further clarify the entity: for example, they define the function body or allocate memory for the object. `extern unsigned int counter_calls;` declares the object, while `unsigned int counter_calls = 0U;` defines it within a `.c` file. Do not place the definition of an externally declared, modifiable variable in the header file. `int x;` at the file level is a **tentative definition**, not just a declaration; portability should not depend on historical compiler extensions that combine such definitions across files.

## Self-contained Headers and Macros

In [counter.h](../src/modules/counter.h), **header guards** prevent the contents from being processed multiple times within a single compilation unit. They do not prevent the duplication of an external definition between two different units. A header file should be self-contained: it should include headers for the types in its interface. The implementation includes its own header file first, so that the compiler can check the consistency of the declaration and definition.

Macros are lexical substitutions, without the usual function parameter checking. Parentheses around arguments and the result help with operator precedence, but they do not prevent the re-evaluation of an argument. A macro like `SQUARE(x)` with two uses of `x` is dangerous for `i++`. A small, typed operation is often better expressed as a `static inline` function: its argument is evaluated once, and the definition can be placed in the header file due to internal linkage.

`#if` selects text at the preprocessor stage. `if` chooses a branch at runtime. `#ifdef` checks for the existence of a macro, not the value of a C variable. For macro names and header protection, choose your own prefix; do not use reserved identifiers with leading underscores or the names of the standard library.

### Trace the Contract Across Three Files

In [counter.h](../src/modules/counter.h), the compiler sees the type of `counter_next`. In [main.c](../src/modules/main.c), it checks the call using this type, without reading [counter.c](../src/modules/counter.c). When compiling `counter.c`, the same header file allows comparison of the declaration type with the definition type. If the signature is only corrected in the header file, recompiling the implementation will detect the conflict. If the header is not included in the implementation or one object file remains old, the call and definition can be checked independently under different contracts.

Therefore, the build rules for both `.o` files in the [Makefile](../Makefile) depend on `counter.h`: any changes to the header file must trigger a rebuild of the implementation and the calling code. A header guard controls how often a header’s contents are included **during one compilation**. The dependency in the Makefile specifies **when to repeat the compilation**.

## Practice: Viewing Intermediate Results

Source files: [main.c](../src/modules/main.c), [counter.c](../src/modules/counter.c), [counter.h](../src/modules/counter.h).

```sh
make stages
./build/12_modules
```

`build/main.i` – the output of the preprocessor (`cc -E`), `build/main.s` – the assembly text (`cc -S`), `build/modules_main.o` and `build/counter.o` – object files (`cc -c`). The final step of the build process calls `cc` without `-c` to run the linker with the necessary runtime libraries. The assembly text depends on the target architecture.

Expected output: `ids=1,2 calls=2`. In the [Makefile](../Makefile), the headers are listed as dependencies: any changes to the interface should recompile the dependent `.o` files. The simple command `cc *.c` for the entire project is incorrect because the example programs have different `main` functions.

## Exercises

1. Find the declaration of `counter_next` in the `.i` file and explain why the body of the function from `counter.c` is not included there.
2. Add `counter_reset` through a header and implementation; call it from `main`, and check the value of the counter after resetting.
3. Explain why the two `#include "counter.h"` in the example do not result in a duplicate definition.

<details>
<summary>Self-check</summary>

`.i` contains only the included text of its single translation unit. The body of the other unit becomes available to the linker as a symbol in the `.o` file. A header guard admits the contents only on the first inclusion within a translation unit; the `static inline` definition does not create a common external symbol that would conflict between units.

</details>

**Further reading:** Effective C, Chapter 9 and Chapter 10, *Structuring a Simple Program*; Modern C, §§2.2–2.3, 8.1.1, 10.1–10.2, 17.1.
