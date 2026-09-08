# 10. struct, alignment, padding, enum и union

[Назад](09-strings.md) · [Курс](../README.md) · [Далее](11-io-errors.md)

**Цель:** проектировать составные значения и отделять их смысл от binary layout.

## Struct и копирование

`struct Record` объединяет members разных типов в один object. Доступ: `record.count`, через pointer: `p->count`, что соответствует `(*p).count`. **Designated initializers** позволяют писать `.count = 42` и делают инициализацию независимой от порядка перечисления полей в initializer. Неуказанные members при aggregate initialization инициализируются как для static storage.

Assignment `b = a` копирует значение struct, включая значения members, являющихся arrays. Однако pointer member копируется как pointer: данные за ним не клонируются. Для struct, владеющего allocation, такая **shallow copy** может создать двух owners и double-free. В Python присваивание имени самому object вообще не создаёт копию; аналогии нужно проводить отдельно для каждого действия.

`typedef` вводит alias, а не новый distinct type. `typedef struct { ... } IntVec` позволяет использовать `IntVec` без слова `struct`. **Compound literal** `(IntVec){0}` создаёт unnamed object; assignment из него удобно возвращает vector в пустое состояние. В C17 block-scope compound literal имеет automatic lifetime до конца enclosing block, поэтому возвращать pointer на него опасно так же, как pointer на local.

## Alignment и padding

**Alignment** ограничивает допустимые addresses начала object данного типа. **Padding** — промежутки между members и/или в конце struct, которые implementation добавляет, например, ради alignment. Размер struct включает padding. Members располагаются в порядке declaration, но не обязательно вплотную; в начале struct padding нет.

Для распространённой модели с `char=1`, `int=4`/alignment 4 и `short=2` возможна такая схема `Record` из примера:

```mermaid
flowchart LR
    A["offset 0: tag, 1 byte"] --> B["offsets 1–3: padding"]
    B --> C["offsets 4–7: count"]
    C --> D["offsets 8–9: code"]
    D --> E["offsets 10–11: tail padding"]
```

Это **пример ABI layout**, не требование языка. Измерьте `sizeof`, `_Alignof` и `offsetof` на своей платформе. `_Alignas` задаёт более строгий alignment для подходящего declaration; не используйте произвольные casts для обхода требований. Compiler extensions вроде packed struct могут создать unaligned accesses и привязать формат к compiler.

Не сравнивайте structs через `memcmp` ради semantic equality: padding bytes могут различаться при равных members. Для сравнения пишите проверку нужных полей. Не сохраняйте `sizeof(struct)` bytes как переносимый wire format: мешают padding, endianness, размеры типов и pointers. Serialization должна явно кодировать поля и byte order.

## Enum, union и flexible array member

**Enum** даёт именованные integer constants; это не автоматическая runtime validation всех значений. **Union** позволяет members делить один storage. Размер должен вмещать largest member с нужным alignment. В **tagged union** отдельный `enum kind` указывает, какое значение хранится. Поддерживать согласованность tag и member обязан код; C не даёт автоматического pattern matching.

Чтение другого union member связано с интерпретацией representation и может встретить trap representation; для обычных вариантов данных читайте member по tag. Это не механизм portable serialization.

**Flexible array member** — последний member вида `unsigned char data[]` в struct с другим именованным member. `sizeof` не включает его elements; allocation рассчитывают отдельно как `sizeof *object + count * sizeof object->data[0]`, проверяя overflow и сложения, и умножения. Он полезен для header + payload в одном allocation; в курсе достаточно знать этот pattern.

## Практика

[10_layout.c](../src/10_layout.c):

```sh
make build/10_layout
./build/10_layout
```

`original=42, copy=99` показывает независимость скопированных integer members; offsets зависят от platform ABI.

1. Переставьте members и сравните `sizeof`. Почему уменьшение размера не всегда важнее совместимости API?
2. Напишите semantic equality для `Record`.
3. Добавьте вариант boolean в tagged union и обработайте его в `switch`.

<details>
<summary>Самопроверка</summary>

Смена порядка members может сократить padding и изменить ABI. Equality сравнивает `tag`, `count`, `code` отдельно. Новый tag должен соответствовать инициализированному union member и иметь ветку обработки.

</details>

**Книги:** Effective C, глава 2, *Structure*, *Union*, *Alignment*, и глава 6, *Flexible Array Members*; Modern C, §§5.5–5.6.4, 6.3–6.4, 12.2, 12.7, 13.1.3.
