# 04. Objects, addresses и sizeof

[Назад](03-expressions.md) · [Курс](../README.md) · [Далее](05-pointers.md)

**Цель:** различать object, значение, address и storage самого pointer.

## Что такое object

**Object** в C — область data storage, содержимое которой может представлять значения. Это не обязательно объект с методами: переменная `int`, array и отдельный элемент array — objects. Функция имеет тип, но не является object. **Identifier** — имя в исходном тексте, а **value** — текущее значение object.

Объявление `unsigned int value = 0x1234U` задаёт object с declared type и initial value. `&value` получает pointer на него. Для обычной платформы address можно представлять как положение в virtual address space процесса. Это не физический адрес RAM, не постоянный ID и не переносимый ключ для сохранения на диск.

В CPython `id(obj)` связан с деталями реализации identity; из этого не следует, что C pointer — аналог Python integer с ID. C задаёт правила типов, допустимых операций и lifetime pointer target.

```mermaid
flowchart LR
    P["object pointer: собственный storage"] -->|"содержит pointer value"| V["object value: unsigned int"]
    AP["&pointer: address pointer object"] --> P
    AV["&value: address value object"] --> V
```

У pointer variable есть собственный address, размер и lifetime. Размер `pointer` и размер `*pointer` — разные вопросы. На распространённой 64-bit платформе object pointer часто занимает восемь bytes, `int` — четыре; ISO C не фиксирует эти числа и не обещает одинаковый размер всех разновидностей pointers.

## sizeof и object representation

`sizeof expression` или `sizeof(type)` возвращает число C bytes с типом `size_t`. Для обычного типа expression не вычисляется: `sizeof(n++)` не увеличивает `n`. Compiler может предупредить о бесполезном side effect. **Исключение — некоторые случаи variably modified types / VLA**, где вычисление размера может требовать runtime evaluation. Основной курс использует fixed-size arrays и explicit heap allocation.

`sizeof` — не запрос «сколько памяти осталось по этому address». Для `malloc` pointer оператор возвращает размер pointer, а размер allocation нужно хранить отдельно. `sizeof(void)` и `sizeof(function)` не являются допустимым portable ISO C, хотя встречаются как extensions.

Object representation можно читать через `unsigned char *`. Это специальное разрешение языка для работы с bytes. В [04_addresses.c](../src/04_addresses.c) такой view проходит ровно `sizeof value` bytes; он не меняет исходный тип `value`.

Для печати object pointer используйте `%p` и `(void *)pointer`. Формат адреса implementation-defined; адреса могут меняться между запусками. Побайтовый вывод числа `0x1234U` на обычной little-endian машине начнётся с `34 12`, на big-endian расположение другое; возможные padding bytes не имеют полезного числового смысла.

## Практика

```sh
make build/04_addresses
./build/04_addresses
```

Найдите в выводе address исходного object, значение pointer и address самого pointer. Первые два должны обозначать один object. Предсказывать конкретные адреса не нужно.

1. Замените тип значения на `unsigned long`, исправив формат `%u` на `%lu`. Сравните object size и pointer size.
2. Временно замените `sizeof n` на `sizeof(n++)`. Проверьте, что `n` остался 5, и прочитайте warning, если он появился.
3. Объясните, почему сохранённый address нельзя использовать после перезапуска программы.

<details>
<summary>Самопроверка</summary>

`sizeof *pointer` меняется вместе с типом target. `sizeof pointer` задаётся pointer type и платформой. Address имеет смысл в контексте живого object и текущего выполнения; после перезапуска ни прежнего lifetime, ни прежнего mapping нет.

</details>

**Книга:** глава 2, *Entities*, *Pointer*; глава 4, *sizeof Operator*; глава 8, *Endian*.
