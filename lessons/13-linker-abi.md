# 13. The Linker, Libraries, and ABI

[Previous](12-compilation-units.md) · [Course](../README.md) · [Next](14-undefined-behavior.md)

**Goal:** To explain symbol resolution and understand why the same function name does not guarantee binary compatibility.

## What the Linker Does

An object file contains machine code, data, symbols, and relocation information. To call `counter_next`, the compiler may generate a reference to an unknown location for the function. **The linker** combines the input files, resolves references to symbols, and applies **relocations** – adjustments to references based on the location of the code and data. The result is an executable file or a library.

**External linkage** links declarations of one entity across translation units. **Internal linkage**, typically defined with `static` at the file level, restricts this linkage to a single unit. A regular local identifier has no linkage. Local `static` defines the storage duration, while `static` at the file level also affects linkage – the meaning of the keyword depends on the context.

```mermaid
flowchart LR
    M["main.o: requires counter_next"] --> L{"Symbol resolution"}
    C["counter.o: defines counter_next"] --> L
    L --> E["Linked executable"]
    X["Missing definition"] --> U["Error: undefined symbol"]
    Y["Two external definitions"] --> D["Error: duplicate definition"]
```

A linker error is not undefined behavior in a running program: `undefined symbol` means that the linker could not resolve a reference. A typical C linker usually does not verify the complete types of functions between translation units. Incompatible function signatures can successfully link and lead to undefined behavior when called. Link-time optimization (LTO) can sometimes help diagnose a mismatch, but the header file remains essential.

## API and ABI

The **Application Programming Interface (API)** describes the source interface: declarations, the meaning of operations, resource ownership, and error handling rules. The **Application Binary Interface (ABI)** describes the interaction between compiled components: argument passing through registers and the stack, return values, type sizes and alignment, structure field layout, symbol naming conventions, and other platform-specific details.

For example, the calling and called functions must agree on whether a structure is passed through registers or memory. Changing the order of fields or the calling convention can break the compatibility of already compiled files. Even with a single set of machine instructions, operating systems can have different ABIs. For AArch64, there is an [official AAPCS64 specification](https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst); platforms may have additional rules.

Practical data models: LP64 typically has a 32-bit `int` and 64-bit `long` and pointers; LLP64 has 32-bit `int` and `long`, and 64-bit pointers. These are conventions, not deductions from the term "64-bit," and are not a general ISO C guarantee. [13_abi.c](../src/13_abi.c) measures the actual sizes and shows how a structure is passed by value.

When calling C from Python, for example, using `ctypes`, you must agree on types, field layout, and memory ownership with the library's ABI. An incorrect prototype here can also cause problems. Data serialization requires its own format and does not depend on the ABI.

### Why replacing a library does not replace recompiling the client

Imagine that a library swaps the positions of two fields of the same size in a public structure. The old client already contains an offset to read the first field. If only the library is replaced, the names of the exported functions may remain the same, as can the size of the structure, and the loading will proceed. However, the old machine code will read the wrong field. Recompiling the client with a new header will provide the new offset: the original code that accessed the field by name will not need to be changed. This is an example of changing the ABI without requiring changes to such original code.

If a client only receives a pointer to an opaque type, it does not calculate the structure's size or access its fields by their offsets. With unchanged exported signatures and contracts, the internal layout can be changed without affecting the existing client.

## Libraries and Opaque Types

A **static library** (e.g., `.a` in Unix-like systems) is an archive of object files; the linker selects the necessary elements. The archive’s position on the linker command line matters for some linkers. A **shared library** (e.g., `.so` in Linux or `.dylib` in macOS) allows for some linking to be performed dynamically through a dynamic loader; compatibility of the ABI and the availability of the library at runtime are required. The `#include` directive does not perform either static or dynamic linking.

For a stable interface, an **opaque type** is useful: the header declares `struct Counter;` and functions with `struct Counter *`, while the complete definition is hidden in `.c`. The client can store a pointer, but it does not know `sizeof(struct Counter)` or access its fields. The use of creation and destruction functions ensures ownership and allows for changes to the internal data layout without exposing it to the client.

## Practice

```sh
make build/12_modules build/13_abi
nm build/counter.o
ar rcs build/libcounter.a build/counter.o
cc build/modules_main.o build/libcounter.a -o build/modules_archive
./build/modules_archive
./build/13_abi
```

`nm` should show the definition of `counter_next`; in macOS, symbols may have leading underscores. To intentionally create a build error, run `cc build/modules_main.o -o build/modules_missing`: the absence of `counter.o` or the library should result in a non-zero exit code and a message about unresolved symbols. This step intentionally does not create a working program.

1. Find the external symbols and the local `current` in the object file; the exact names depend on `nm`.
2. Design an opaque counter header: who allocates and deallocates the object?
3. Explain why protection against duplicate header inclusion does not fix multiple definitions of the external function.

<details>
<summary>Self-check</summary>

The client calls `counter_create`, receives an owning pointer, and later passes it to `counter_destroy`. Header protection only works within a single translation unit, and the conflict arises between translation units. `static` can hide the symbol, but mechanically adding it instead of correctly separating the interface and implementation should not be done.

</details>

**Further reading:** Effective C, Chapter 10, *Opaque Types*, *Executables*, *Linkage*, *Building the Code*; Modern C, §§10.1, 13.2–13.3. The ABI is extended as a separate practice because it is explicitly needed in the course program.
