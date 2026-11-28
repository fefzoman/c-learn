# C для Python-разработчика

Курс на русском для человека, который уже умеет программировать. Здесь основной акцент — на типах, представлении данных, памяти, контрактах функций и сборке. Термины `pointer`, `heap`, `object lifetime`, `undefined behavior` и другие сохранены на английском, чтобы документация и сообщения инструментов читались без повторного перевода.

Материал дополнен по **Effective C, 2nd Edition** (Robert C. Seacord) и **Modern C, 3rd Edition** (Jens Gustedt) из [books](books). У каждой книги есть EPUB и PDF. [Карта книг](lessons/book-map.md) показывает, какие разделы использованы и какие темы добавлены к исходному запросу. Читать книги целиком перед курсом не требуется.

## Как заниматься

Идите по порядку. На урок отведите ориентировочно 45–90 минут, на итоговый проект — несколько занятий. Сначала предскажите результат примера, затем запустите его, объясните расхождения и выполните упражнения. Сверяйтесь с раскрывающейся самопроверкой после собственной попытки. Новые практические `.c` и `.h` тоже сохраняйте в `src`, например в `src/exercises`.

Основной путь использует **C17**, отдельный урок показывает **C23**. Это позволяет изучать современный стиль C без зависимости всех примеров от полноты поддержки C23. Термины и различия версий отмечены в тексте. Основные примеры рассчитаны на hosted implementation на macOS/Linux с Clang или GCC, GNU Make и Python 3 для проверок. Windows удобнее использовать через WSL; команды для native MSVC здесь не приведены.

## Быстрый старт

Все команды в курсе выполняются **из корня проекта**. Сначала проверьте имеющиеся инструменты:

```sh
cc --version
make --version
python3 --version
make
./build/01_intro
make check
```

[Makefile](Makefile) содержит команды сборки. `make` собирает обычные примеры; `make check` дополнительно запускает их, проверяет parsing, рост vector и CLI. Python используется только как runner; весь изучаемый C-код находится в `src`.

```sh
make build/06_arrays
./build/06_arrays
make check-sanitize
make c23
./build/c23/16_c23
./build/c23/16_checked
```

`make check-sanitize` использует AddressSanitizer и UndefinedBehaviorSanitizer и отдельную папку `build/sanitize`. Для C23 нужны поддержка языка компилятором и соответствующие headers; подробности в [уроке 16](lessons/16-c23.md). Намеренно ошибочные программы собираются только через `make ub` и запускаются вручную по [уроку 15](lessons/15-debugging.md).

При смене compiler flags используйте новый build directory, например `make BUILD=build/release CFLAGS='-O2 -g' check`: Make не отслеживает изменение flags как зависимость. Выбор компилятора: `make CC=clang`; для отдельной установленной версии GCC укажите её имя через `CC`.

## Уроки

| № | Урок | Практика |
|---|---|---|
| 01 | [Модель C и первый запуск](lessons/01-model-and-tools.md) | [intro](src/01_intro.c) |
| 02 | [Integers, bits, conversions и floating point](lessons/02-numbers.md) | [integers](src/02_integers.c) |
| 03 | [Expressions, functions и control flow](lessons/03-expressions.md) | [expressions](src/03_expressions.c) |
| 04 | [Objects, addresses и sizeof](lessons/04-objects-addresses.md) | [addresses](src/04_addresses.c) |
| 05 | [Pointers, indirection и const](lessons/05-pointers.md) | [pointers](src/05_pointers.c) |
| 06 | [Arrays, array decay и pointer arithmetic](lessons/06-arrays.md) | [arrays](src/06_arrays.c) |
| 07 | [Scope, object lifetime, stack frame и heap](lessons/07-lifetime.md) | [lifetime](src/07_lifetime.c) |
| 08 | [malloc, free, realloc и ownership](lessons/08-allocation.md) | [allocation](src/08_allocation.c) |
| 09 | [Strings, buffers и UTF-8](lessons/09-strings.md) | [strings](src/09_strings.c) |
| 10 | [struct, alignment, padding, enum и union](lessons/10-struct-layout.md) | [layout](src/10_layout.c) |
| 11 | [I/O, parsing и обработка ошибок](lessons/11-io-errors.md) | [I/O](src/11_io.c), [parser](src/project/parse.c) |
| 12 | [Preprocessor и compilation units](lessons/12-compilation-units.md) | [module](src/modules/main.c), [implementation](src/modules/counter.c) |
| 13 | [Linker, libraries и ABI](lessons/13-linker-abi.md) | [ABI](src/13_abi.c), [header](src/modules/counter.h) |
| 14 | [Undefined behavior и aliasing](lessons/14-undefined-behavior.md) | [representation](src/14_representation.c) |
| 15 | [Debugger, sanitizers и tests](lessons/15-debugging.md) | [assertions](src/15_assertions.c), [UB labs](src/unsafe) |
| 16 | [Что меняет C23](lessons/16-c23.md) | [C23](src/16_c23.c), [checked arithmetic](src/16_checked.c) |
| 17 | [Callbacks, restrict, volatile и atomics](lessons/17-callbacks-qualifiers.md) | [callbacks](src/17_callbacks.c) |
| 18 | [Проект: CLI с dynamic array](lessons/18-project.md) | [project](src/project/main.c), [tests](src/project/test_project.c) |
| 19 | [Threads, atomics и memory consistency](lessons/19-threads-atomics.md) | [threads](src/19_threads.c), отдельный `make threads` |

Уроки 20–27 дополняют основной маршрут: они рассчитаны на читателя, который уже прошёл уроки 01–19.

| № | Углублённый урок | Практика |
|---|---|---|
| 20 | [Численные функции, время и среда процесса](lessons/20-runtime-numerics.md) | UTC-отметка и режим округления |
| 21 | [Текстовые и двоичные потоки](lessons/21-stream-formats.md) | [Двоичная запись](src/21_binary.c), преобразование разрезанного UTF-8 |
| 22 | [Вариативные и обобщённые интерфейсы](lessons/22-generic-interfaces.md) | Журнал с местом вызова и `_Generic` |
| 23 | [Размер во время выполнения и дополнения C23](lessons/23-storage-extensions.md) | Динамическая матрица и фиксированный `enum` |
| 24 | [Переходы, сигналы и синхронизация](lessons/24-control-concurrency.md) | [Производитель и потребитель](src/24_mailbox.c), публикация release/acquire |
| 25 | [Стиль, компоненты и диагностика](lessons/25-engineering.md) | Статический анализ и профиль обхода массива |
| 26 | [Рекурсивный спуск](lessons/26-recursive-descent.md) | [Разбор вложенных групп](src/26_groups.c), ошибки и предел глубины |
| 27 | [Жизненный цикл потоков и согласованность](lessons/27-thread-lifecycle.md) | [Отсоединённые потоки](src/27_detached.c), живучесть и сравнение порядков памяти |

```mermaid
flowchart TD
    A["01–03: модель, типы, expressions"] --> B["04–06: objects, pointers, arrays"]
    B --> C["07–10: lifetime, ownership, layout"]
    C --> D["11–13: I/O, compilation, linker, ABI"]
    D --> E["14–17: UB, инструменты, C23, callbacks"]
    E --> F["18: самостоятельное расширение проекта"]
    F --> G["19: введение в concurrency"]
```

## Покрытие обязательных понятий

| Понятие | Основной урок |
|---|---|
| representation of integers | 02 |
| address, sizeof | 04 |
| pointer | 05 |
| arrays, array decay | 06 |
| stack, stack frame, heap, object lifetime | 07–08 |
| malloc / free | 08 |
| struct, alignment | 10 |
| compilation units | 12 |
| linker, ABI | 13 |
| undefined behavior | 14–15 |

[Глоссарий](lessons/glossary.md) — короткие определения с переходами к урокам. [Карта книги и источников](lessons/book-map.md) — пояснение дополнений и навигация для углубления.

## Критерий завершения

Вы можете объяснить, почему `sizeof array` отличается от `sizeof pointer`, восстановить ownership и object lifetime по коду, найти риск overflow до `malloc`, отделить compile error от linker error и исправить sanitizer report. Затем добавьте чтение чисел из файла в итоговый проект и сохраните его контракты и проверки.
