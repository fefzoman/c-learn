# Карта книг и источников

[Курс](../README.md) · [Глоссарий](glossary.md)

## Что разобрано

В `books` находятся две книги, каждая в двух форматах:

- Robert C. Seacord, **Effective C, 2nd Edition**: [EPUB](<../books/Seacord Robert - Effective C, 2nd Edition - 2025.epub>), [PDF](<../books/Seacord Robert - Effective C, 2nd Edition - 2025.pdf>).
- Jens Gustedt, **Modern C, 3rd Edition**: [EPUB](<../books/Gustedt Jens - Modern C, 3rd Edition - 2025.epub>), [PDF](<../books/Gustedt Jens - Modern C, 3rd Edition - 2025.pdf>).

Для составления курса разобраны EPUB containers: оглавления NCX и текст выбранных XHTML sections. Проверены разделы о types, conversions, sequencing, lifetime, allocation, strings, I/O, compilation, effective types, diagnostics, qualifiers и concurrency. Это тематическое чтение выбранных разделов, а не заявление о постраничном прочтении обеих книг. PDF служат альтернативным форматом чтения; pagination между файлами/viewers может различаться.

Уроки и практические программы написаны для этого проекта. Они не являются последовательным переводом книг. Сначала выделены зависимости обязательных понятий, затем по оглавлениям найдены пробелы, после чего соответствующие разделы использованы для уточнения объяснений и упражнений. Имена sections оставлены на английском для поиска в reader.

## Навигация по урокам

В колонке Effective C указана глава и характерные section names; в Modern C — номера sections из оглавления third edition. Это точечные маршруты для углубления, а не требование прочитать всё перечисленное перед уроком.

| Урок | Effective C, 2nd Edition | Modern C, 3rd Edition |
|---|---|---|
| [01: модель](01-model-and-tools.md) | 1: *Compiling and Running a Program*, *Portability* | 1.2; 5.1 *The abstract state machine* |
| [02: числа](02-numbers.md) | 3: *Integers*, *Arithmetic Conversion*, *Floating-Point Representation*; 4: *Bitwise Operators* | 4.2; 5.4; 5.7 *Binary representations*; 8.2 |
| [03: expressions](03-expressions.md) | 4: *Order of Evaluation*; 5: *Control Flow* | 3; 4.6; 7.1; 19.2 *Sequencing* |
| [04: objects](04-objects-addresses.md) | 2: *Entities*; 4: *sizeof Operator*; 8: *Endian* | 5.1.3; 12.1 *A uniform memory model* |
| [05: pointers](05-pointers.md) | 2: *Swapping Values*, *Pointer*, *const* | 11.1 *Pointer operations*, включая *Pointer validity* |
| [06: arrays](06-arrays.md) | 2: *Array*; 4: *Pointer Arithmetic* | 6.1; 11.3 *Pointers and arrays* |
| [07: lifetime](07-lifetime.md) | 2: *Scope*, *Storage Duration*; 6: *The Heap and Memory Managers* | 13.2 *Storage duration, lifetime, and visibility*; 13.5 |
| [08: allocation](08-allocation.md) | 6: *Memory Management*, *Memory States* | 13.1.1–13.1.2: varying array size и consistency |
| [09: strings](09-strings.md) | 7: *Characters and Strings* | 6.1.5; 8.5; 14.3–14.5: extended characters, UTF, conversion |
| [10: struct](10-struct-layout.md) | 2: *Structure*, *Union*, *Alignment*; 6: *Flexible Array Members* | 5.5; 5.6.4; 6.3–6.4; 12.2; 12.7; 13.1.3 |
| [11: I/O](11-io-errors.md) | 8: *Input/Output* | 8.1.3; 8.4–8.5; 14.1–14.2; 15.6 *Error checking and cleanup* |
| [12: compilation](12-compilation-units.md) | 9: *Preprocessor*; 10: *Structuring a Simple Program* | 2.2–2.3; 8.1.1; 10.1–10.2; 17.1 |
| [13: linker / ABI](13-linker-abi.md) | 10: *Opaque Types*, *Executables*, *Linkage*, *Building the Code* | 10.1; 13.2–13.3; ABI дополнен platform specification и измерением |
| [14: UB / aliasing](14-undefined-behavior.md) | 1: *Implementation-Defined*, *Unspecified*, *Undefined Behavior*; 4, 6 | 12.4–12.7: pointer conversions, effective types, alignment; 15.1 |
| [15: диагностика](15-debugging.md) | 11: *Assertions*, *Static Analysis*, *Dynamic Analysis*, *AddressSanitizer* | 8.8; 15; 16.4 *Measurement and inspection* |
| [16: C23](16-c23.md) | Appendix: *The Fifth Edition of the C Standard (C23)* | 5.6.5; 5.7.7; 8.2; 18.2–18.3; appendices B–C |
| [17: callbacks](17-callbacks-qualifiers.md) | 2: *Type Qualifiers* | 11.4 *Function pointers*; 16.1–16.4; 18.1.5–18.1.6 |
| [18: проект](18-project.md) | 6, 8, 10–11 | 10.1; 13.1.1–13.1.2; 14.1; 15.6 |
| [19: concurrency](19-threads-atomics.md) | Thread storage упоминается в главе 2; отдельный источник — Modern C | 19.2; 20 *Threads*; 21 *Atomic access and memory consistency* |

### Углублённые уроки

| Урок | Effective C, 2nd Edition | Modern C, 3rd Edition |
|---|---|---|
| [20: численные функции и среда](20-runtime-numerics.md) | 3: *Floating-Point Representation*; приложение: *IEEE Floating-Point Support* | §§5.3.1, 8.3, 8.6–8.8 |
| [21: форматы потоков](21-stream-formats.md) | 7: *Character Conversion*; 8: *Stream Orientation*, *Reading Formatted Text Streams*, *Reading from and Writing to Binary Streams* | §§14.2–14.6 |
| [22: вариативность и выбор по типу](22-generic-interfaces.md) | 9: *Macro Replacement*, *Type-Generic Macros*, *Predefined Macros* | §§17.2–17.5, 18.1.4, 18.1.7, 18.2–18.4 |
| [23: дополнительные способы хранения](23-storage-extensions.md) | 2: *Variably Modified Types*; 6: *Memory Management*, *Other Dynamically Allocated Storage*; приложение: *Enumeration Types* | §§5.6.5, 5.7.7, 6.1, 13.1, 18.3; приложения B–C |
| [24: переходы, сигналы и синхронизация](24-control-concurrency.md) | — | §§19.5–19.6, 20.2–20.7, 21.1–21.4 |
| [25: стиль, компоненты и инструменты](25-engineering.md) | 10: *Coupling and Cohesion*; 11: *Static Analysis*, *Dynamic Analysis* | главы 9–10, §§16.1–16.4 |
| [26: рекурсивный спуск](26-recursive-descent.md) | — | §§19.1–19.4 |
| [27: жизненный цикл потоков и согласованность](27-thread-lifecycle.md) | — | §§20.3, 20.6–20.7, 21.1–21.4 |

## Что добавлено сверх первоначального списка

| Дополнительное понятие | Почему нужно для обязательных тем | Где изучается |
|---|---|---|
| Abstract machine, implementation-defined / unspecified behavior | Отделяют правила C от случайного наблюдения machine code | 01, 14 |
| Integer promotions, usual arithmetic conversions, checked arithmetic | Без них легко неверно рассчитать index, allocation size или overflow | 02, 08, 16 |
| Floating-point model, rounding, bit operations, endianness | Дополняют representation и помогают читать реальный binary code | 02, 04 |
| Lvalue, pass by value, pointer-to-pointer, const | Объясняют mutation и output parameters без ложной аналогии с Python references | 03–05 |
| Sequencing, short-circuit evaluation | Нужны, чтобы не получить UB в expression до любого malloc | 03, 14 |
| Scope / storage duration / linkage | Разделяют видимость имени, lifetime object и связь между units | 07, 12–13 |
| Ownership, borrowing, failure contracts, realloc invalidation | Делают malloc/free пригодными для реального API | 08, 18 |
| Strings, capacity, NUL, UTF-8, locale | Основной источник ошибок array bounds и неверной длины | 09, 11 |
| Padding, semantic equality, serialization | Объясняют, почему sizeof(struct) не задаёт portable file format | 10, 13 |
| Initialization, typedef, compound literals, tagged union, flexible array member | Дают практические способы выражать typed state и variable payload | 10, 18 |
| Stream state, EOF, errno, parsing, cleanup | Нужны для программы, принимающей реальные внешние данные | 11, 18 |
| Header guards, macros, static inline, opaque type | Связывают compilation units с поддерживаемыми API | 12–13 |
| Effective type, strict aliasing | Объясняют UB, которое не видно по одному address и size | 14; углублено по Modern C §12.6 |
| Debugger, assertions, sanitizers и regression scenarios | Позволяют исследовать и проверять собственную практику | 15, 18 |
| Function pointers и context contracts | Основа generic callbacks и library interfaces | 17 |
| Restrict, measurement и algorithmic complexity | Связывают correctness и performance без угадывания optimization | 17–18 |
| Threads, atomics, data race, happens-before | Не позволяют принять volatile или обычный shared pointer за synchronization | 19; добавлено по Modern C 20–21 |

## Короткий маршрут чтения

После уроков 04–08 откройте Effective C главы 2 и 6 на отмеченных sections. После урока 14 прочитайте Modern C §§12.4–12.7: они уточняют, почему корректные bytes ещё не означают корректный typed access. При работе над проектом особенно полезны Effective C глава 10 и Modern C §§10.1, 13.1.2, 15.6. Для concurrency сначала главы 20–21 Modern C, а уже затем эксперименты с memory orders.

За пределами курса остаются детали встроенных систем и регистров устройств, SIMD, реализация полноценной библиотеки Unicode и распределителя памяти, освобождение памяти в неблокирующих структурах и интерфейс расширений CPython.

## Дополнительные первичные источники

- [WG14 N3096](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3096.pdf): открытый working draft C23 для точной проверки правил и поиска по именам library functions. Это не финальная опубликованная редакция ISO.
- [Clang C language status](https://clang.llvm.org/c_status.html): поддержка language features; её нужно отличать от headers/library конкретного SDK.
- [AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html), [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html), [ThreadSanitizer](https://clang.llvm.org/docs/ThreadSanitizer.html): официальные flags, ограничения и поддерживаемые проверки.
- [Arm AAPCS64](https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst): пример конкретного ABI с правилами data layout и function calls; не универсальный ABI для всех C platforms.

Проверка runnable examples выполнена локально на macOS arm64, Apple Clang 21. Команды и результаты не являются проверкой всех implementations. Адреса, sizes, padding и assembly намеренно предлагается измерять, а не запоминать как свойства языка.
