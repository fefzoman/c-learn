# 10. Structures, Alignment, Enums, and Unions

[Previous](09-strings.md) · [Course](../README.md) · [Next](11-io-errors.md)

**Goal:** To design composite values and separate their meaning from their location in memory.

## Structures and Copying

The `struct Record` combines fields of different types into a single object. Access: `record.count`, through a pointer: `p->count`, which corresponds to `(*p).count`. **Designated initializers** allow you to write `.count = 42` and make initialization independent of the order of fields in the initializer. Unspecified fields in the initialization of a composite object are initialized according to the rules of static storage.

Assignment `b = a` copies the value of the structure, including the values of the array fields. However, the pointer field is copied as a pointer: the data behind it is not cloned. For a structure that owns a dynamically allocated block, such a **shallow copy** can create two owners and lead to double freeing. In Python, assigning a name to an object does not create a copy; analogies must be drawn separately for each operation.

`typedef` introduces an alias, not a new independent type. `typedef struct { ... } IntVec` allows you to use `IntVec` without the word `struct`. A **compound literal** `(IntVec){0}` creates an unnamed object; assigning from it conveniently returns a dynamic array to an empty state. In C17, such a literal within a block has an automatic lifetime until the end of the encompassing block, so returning a pointer to it is as dangerous as returning a pointer to a local variable.

## Alignment and Padding

**Alignment** restricts the permissible starting addresses of objects of a given type. **Padding** is the space between fields and/or at the end of a structure that an implementation adds, for example, to align data. The size of a structure includes this space. Fields are arranged in the order of declaration, but not necessarily consecutively; there is no padding at the beginning of the structure.

For a common model with a `char` size of 1 byte, an `int` size and alignment of 4 bytes, and a `short` size of 2 bytes, a `Record` structure might look like this:

```mermaid
flowchart LR
    A["Offset 0: tag, 1 byte"] --> B["Offsets 1–3: padding"]
    B --> C["Offsets 4–7: count"]
    C --> D["Offsets 8–9: code"]
    D --> E["Offsets 10–11: trailing padding"]
```

This is an **example of ABI-compliant layout**, not a language requirement. Measure `sizeof`, `_Alignof`, and `offsetof` on your platform. `_Alignas` specifies stricter alignment for the corresponding declaration; do not use arbitrary pointer casts to bypass these requirements. Compiler extensions for packed structures can create misaligned memory accesses and tie the format to a specific compiler.

Trailing padding becomes clearer in the array `struct Record rows[2]`. In the shown scheme, the fields of the first element end before offset 10. If the second element started there, its `count` would be at offset 14 from the beginning of the array and would not be aligned on 4. With an element size of 12, the second `count` would be at offset 16. The element stride is equal to the full `sizeof rows[0]`, not the sum of the field sizes.

Do not compare structures using `memcmp` to check for value equality: padding bytes can differ even with equal fields. To compare, check the relevant fields. Do not write `sizeof(struct)` raw bytes as a portable transfer format. Padding, byte order, type sizes, and pointers make the representation nonportable. Serialization should explicitly encode fields and byte order.

## Enumerations, Unions, and Flexible Arrays

An **enumeration (enum)** provides named integer constants; it does not automatically check all possible values at runtime. A **union** allows fields to share a single memory region. Its size must accommodate the largest field with the required alignment. In a **tagged union**, a separate `enum kind` field indicates which variant is stored. Maintaining the consistency of the tag and the field is the responsibility of the code; there is no automatic C-style pattern matching.

Reading another field of a union involves interpreting the representation and may encounter a **trap representation** – a set of bits that is invalid as a type value. For a tagged value, choose which member to read based on the tag. A union is not a mechanism for portable serialization.

If a record can store a number or text, switching between variants changes two fields: the union's data and the tag. When creating a record, the chosen field and corresponding tag are written; when reading, the tag is first selected, and then the field is accessed. If the tag comes from outside, an unknown value must be rejected, not interpreted as one of the variants. The `enum` type itself does not provide this level of control.

**Flexible array member** – the last field of type `unsigned char data[]` in a structure with another named field. `sizeof` does not include the elements of this array; memory is calculated separately as `sizeof *object + count * sizeof object->data[0]`, checking for overflow in both addition and multiplication. This technique is useful for placing the header and data in a single block; document how callers should use the extra storage.

## Practice

[10_layout.c](../src/10_layout.c):

```sh
make build/10_layout
./build/10_layout
```

`original=42, copy=99` indicates the independence of the copied integer fields; offsets depend on the ABI of the platform.

1. Rearrange the fields and compare `sizeof`. Why is reducing the size not always more important than interface compatibility?
2. Write a check for equality of the `Record` values.
3. Add a Boolean variant to the union with a tag and handle it in a `switch` statement.

<details>
<summary>Self-check</summary>

Changing the order of fields can reduce padding and change the ABI. The equality check compares `tag`, `count`, and `code` separately. The new tag must correspond to the initialized field in the union and have a corresponding handling branch.

</details>

**Further reading:** Effective C, Chapter 2, *Structure*, *Union*, *Alignment*, and Chapter 6, *Flexible Array Members*; Modern C, §§5.5–5.6.4, 6.3–6.4, 12.2, 12.7, 13.1.3.
