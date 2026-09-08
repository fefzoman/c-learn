# 09. Strings, buffers и UTF-8

[Назад](08-allocation.md) · [Курс](../README.md) · [Далее](10-struct-layout.md)

**Цель:** не смешивать pointer, buffer capacity, string length и число Unicode characters.

## String — это соглашение о данных

У C нет встроенного типа наподобие Python `str`. **C string** — последовательность `char`, заканчивающаяся первым `\0` (**NUL terminator**). Он входит в storage, но не входит в `strlen`. Pointer на начало не содержит информации о capacity и не доказывает наличие terminator в пределах доступного array.

`char word[] = "cat"` создаёт mutable array из четырёх bytes. `const char *literal = "cat"` создаёт pointer на string literal со static storage duration. В C string literal имеет array type без `const`, однако попытка изменить его — UB. `const char *` помогает выразить правильный доступ.

```mermaid
flowchart LR
    A["buffer[0]: c"] --- B["buffer[1]: a"]
    B --- C["buffer[2]: t"]
    C --- D["buffer[3]: NUL"]
    L["strlen = 3"] -.-> C
    S["sizeof buffer = 4"] -.-> D
```

`char s[3] = "cat"` допустим в C, но terminator не помещается: это array из трёх characters, **не C string**. `strlen(s)` или `%s` не имеют права искать ноль за его границей. Для arbitrary binary data используйте pointer плюс explicit length: embedded zero является обычным byte.

## Library contracts

`strlen` ищет terminator и имеет линейную сложность. Не вызывайте его на непроверенном buffer; capacity нельзя восстановить через `strlen`. `strcmp` сравнивает строки, а `p == q` сравнивает pointer values. На identity string literals полагаться нельзя: implementation может объединять одинаковые literals.

`snprintf(dst, capacity, ...)` ограничивает запись и при положительной capacity обеспечивает terminator. Результат — число characters, которое потребовалось бы без terminator, либо отрицательное значение при encoding error. Сначала проверьте `written < 0`, затем `(size_t)written >= capacity`: это truncation. Сам факт использования `snprintf` не отменяет проверки результата.

`strncpy` не является универсальной «безопасной strcpy»: при длинном source terminator может отсутствовать, при коротком заполняется оставшаяся часть. `memcpy` копирует заданное число bytes и требует неперекрывающихся диапазонов. `memmove` допускает overlap. Обе функции требуют правильных размеров и живых объектов.

## Unicode и locale

В UTF-8 один Unicode code point занимает несколько bytes; видимый grapheme может состоять из нескольких code points. `strlen` считает bytes до NUL, не буквы. Python `len(str)` считает code points, что тоже не всегда равно числу видимых символов.

В C17 `u8"Привет"` задаёт UTF-8 literal и в примере содержит 12 bytes текста плюс terminator. Обычная строка без prefix зависит от execution character encoding. В C23 UTF-8 literal связан с `char8_t`; не переносите механически C17 declarations на все C23 character APIs.

Функции `<ctype.h>`, например `toupper` и `isspace`, принимают `EOF` или значение, представимое как `unsigned char`. Поэтому для byte из `char` нужен `(unsigned char)c`. Byte-wise `toupper` не реализует полноценный Unicode case mapping; для него нужен Unicode-aware алгоритм/библиотека.

## Практика

[09_strings.c](../src/09_strings.c):

```sh
make build/09_strings
./build/09_strings
```

Ожидайте `word=bat`, length 3, capacity 4, `bat:42`, `UTF-8 bytes=12`, `overlap=aabc`.

1. Уменьшите `output` до четырёх bytes. Убедитесь, что код распознал truncation.
2. Реализуйте копирование строки в caller-owned buffer: документируйте, меняется ли buffer при нехватке места.
3. Объясните, почему удаление последнего byte UTF-8 строки может повредить текст.

<details>
<summary>Самопроверка</summary>

`bat:42` требует семь bytes вместе с NUL. Для API с отказом без изменения buffer сначала проверьте длину source и capacity, затем копируйте. Удаление byte может обрезать многобайтовую encoding sequence; даже удаление целого code point не всегда удаляет один grapheme.

</details>

**Книги:** Effective C, глава 7; Modern C, §§6.1.5, 8.5, 14.3–14.5.
