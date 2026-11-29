# Glossary

[Course](../README.md) · [Reading map](book-map.md)

Use these terms to look up more detail in C documentation. The linked lessons put the definitions to work in examples.

| Term | Meaning | Lesson |
|---|---|---|
| abstract machine | The C execution model whose observable behavior the compiler must preserve. | [01](01-model-and-tools.md) |
| object | A region of storage for data that can represent values. | [04](04-objects-addresses.md) |
| object representation | The bytes and bits that represent an object’s value, including any padding. | [02](02-numbers.md), [14](14-undefined-behavior.md) |
| address | The location of an object in the memory model, typically in a process’s virtual address space. | [04](04-objects-addresses.md) |
| pointer | A typed value that can point to an object or function, point one past an array, or be null. A variable that stores a pointer is itself an object. | [05](05-pointers.md) |
| dereference / indirection | The operation `*p`, which designates what the pointer points to. It is valid only when the access rules are satisfied. | [05](05-pointers.md) |
| null pointer | A pointer that does not point to an object or a function. Do not dereference it. | [05](05-pointers.md) |
| lvalue | An expression that designates an object. A modifiable lvalue allows a write. | [05](05-pointers.md) |
| sizeof | The operator that gives a size in C bytes as a `size_t`. | [04](04-objects-addresses.md) |
| CHAR_BIT | A macro from `<limits.h>` giving the number of bits in one C byte, not the width of an `int`. | [02](02-numbers.md) |
| INT_MIN / INT_MAX / UINT_MAX | Macros in `<limits.h>` that give the limits of `int` and `unsigned int`. | [02](02-numbers.md) |
| size_t / SIZE_MAX | The unsigned type for object sizes and its maximum value. That maximum is not the amount of free memory. | [02](02-numbers.md), [08](08-allocation.md) |
| intmax_t / uintmax_t / PRIdMAX | Integer types that cover the ranges of the corresponding C17 integer types, and the format macro for printing `intmax_t`. | [02](02-numbers.md) |
| alignment | The restrictions on the addresses at which an object of a given type can start. | [10](10-struct-layout.md) |
| padding | Bits or bytes in a representation that are not part of its ordinary value fields. | [02](02-numbers.md), [10](10-struct-layout.md) |
| endianness | The order of bytes in a multibyte representation. | [02](02-numbers.md), [04](04-objects-addresses.md) |
| two's complement | A signed integer representation in which the most significant bit has negative weight. | [02](02-numbers.md) |
| integer promotions | The conversions of smaller integer types to `int` or `unsigned int` under the language rules. | [02](02-numbers.md) |
| usual arithmetic conversions | The rules for selecting a common arithmetic type for operands. | [02](02-numbers.md) |
| overflow / wraparound | Overflow occurs when the mathematical result is not representable. Unsigned arithmetic instead wraps modulo the size of its range. | [02](02-numbers.md) |
| side effect | A change in state, such as writing to an object or performing I/O. | [03](03-expressions.md) |
| sequencing | The ordering of computations and side effects. | [03](03-expressions.md) |
| array | A contiguous collection of elements of the same type, with bounds determined by its size. | [06](06-arrays.md) |
| array decay | Conversion of an array expression to a pointer to its first element in most contexts. | [06](06-arrays.md) |
| one-past pointer | A pointer to the boundary immediately after an array’s last element. Do not dereference it. | [06](06-arrays.md) |
| pointer arithmetic | Moving in units of the pointed-to type within the allowed bounds. | [06](06-arrays.md) |
| scope | The region of source code in which an identifier is visible. | [07](07-lifetime.md) |
| storage duration | The category of storage: automatic, static, thread, or allocated. | [07](07-lifetime.md) |
| object lifetime | The interval during execution when an object exists. | [07](07-lifetime.md) |
| stack | A common way to store call state, but not a physical structure required by ISO C. | [07](07-lifetime.md) |
| stack frame | The state of a particular function call in a conventional stack model and ABI. | [07](07-lifetime.md) |
| heap | A common name for the mechanism or storage area used for dynamic allocation. | [07](07-lifetime.md), [08](08-allocation.md) |
| ownership | An agreement about who is responsible for a resource’s lifetime and release. | [08](08-allocation.md) |
| borrowed pointer | Temporary access to an object without taking responsibility for its release. | [08](08-allocation.md) |
| dangling pointer | A pointer to an object whose lifetime has ended. | [08](08-allocation.md) |
| memory leak | An allocation that remains live but will never be freed. | [08](08-allocation.md) |
| NUL terminator | The zero character that terminates a C string, distinct from a null pointer. | [09](09-strings.md) |
| capacity / length | How much storage is available versus how many logical elements it holds. A C string also needs room for the terminating NUL. | [09](09-strings.md), [18](18-project.md) |
| struct | A composite type with named members laid out in declaration order. | [10](10-struct-layout.md) |
| tagged union | Storage shared by several variants, with a tag that identifies the variant in use. | [10](10-struct-layout.md) |
| shallow copy | A copy that copies pointer values without cloning the objects they point to. | [10](10-struct-layout.md) |
| compound literal | An unnamed object specified by `(Type){initializer}`. | [10](10-struct-layout.md) |
| flexible array member | A final struct member declared as an array without a bound, used to store a variable amount of data. | [10](10-struct-layout.md) |
| declaration / definition | A declaration introduces a name and type; a definition supplies the entity itself, such as a function body. | [12](12-compilation-units.md) |
| preprocessor | The part of translation that processes includes, macros, and conditional directives. | [12](12-compilation-units.md) |
| compilation unit / translation unit | A source unit processed separately after preprocessing. | [12](12-compilation-units.md) |
| linkage | The rules that determine whether declarations in different places denote the same entity. | [13](13-linker-abi.md) |
| linker | The tool that resolves symbols and combines object files and libraries. | [13](13-linker-abi.md) |
| relocation | Information or an operation used to adjust references when laying out code and data. | [13](13-linker-abi.md) |
| ABI | The binary conventions for calling functions, laying out data, and interoperating between compiled components. | [13](13-linker-abi.md) |
| opaque type | A type whose definition is hidden, used by callers through pointers and interface functions. | [13](13-linker-abi.md) |
| undefined behavior | Behavior for which the standard imposes no requirements. | [14](14-undefined-behavior.md) |
| effective type | The type that determines which accesses to a stored value C allows. | [14](14-undefined-behavior.md) |
| aliasing | Accessing the same storage through more than one expression or pointer. | [14](14-undefined-behavior.md) |
| sanitizer | Instrumentation that detects selected classes of errors at runtime. | [15](15-debugging.md) |
| callback | A function passed to another component for that component to call. | [17](17-callbacks-qualifiers.md) |
| restrict | A promise about how memory is accessed during a particular execution of a block. | [17](17-callbacks-qualifiers.md) |
| volatile | A qualifier for accesses with special semantics, not a substitute for inter-thread synchronization. | [17](17-callbacks-qualifiers.md) |
| invariant | A condition of valid state that the interface’s operations preserve. | [18](18-project.md) |
| data race | Conflicting accesses in different threads, at least one non-atomic, with neither happening before the other. In C this is undefined behavior. | [19](19-threads-atomics.md) |
| happens-before | An ordering relation used to reason about inter-thread access. | [19](19-threads-atomics.md) |
| atomic operation | An indivisible action governed by the rules of the atomic type and the selected memory order. | [19](19-threads-atomics.md) |
| mutex | A mutual-exclusion primitive for protecting critical sections. | [19](19-threads-atomics.md) |
