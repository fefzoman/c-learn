# 12. Preprocessor и compilation units

[Назад](11-io-errors.md) · [Курс](../README.md) · [Далее](13-linker-abi.md)

**Цель:** разнести API и implementation по файлам и понять, что видит compiler при отдельной сборке.

## От source file к translation unit

**Compilation unit** — распространённое название; в ISO C используется термин **translation unit**. Практически это source file после preprocessing: с раскрытыми `#include`, macros и conditional compilation. Два `.c`, включившие один header, остаются двумя разными translation units.

`#include` вставляет preprocessing tokens header в текущую обработку; он не выполняет initialization module как Python `import`. Header обычно содержит declarations и определения types, которые должны знать разные `.c`. Implementation обычной внешней функции помещают в один `.c`.

```mermaid
flowchart LR
    H["counter.h: общий API"] --> M["main.c после preprocessing"]
    H --> C["counter.c после preprocessing"]
    M --> MO["modules_main.o"]
    C --> CO["counter.o"]
    MO --> L["linker"]
    CO --> L
    L --> E["12_modules"]
```

**Declaration** сообщает о name и type. **Definition** дополнительно определяет entity: function body или object storage. `extern unsigned int counter_calls;` объявляет object, а `unsigned int counter_calls = 0U;` в одном `.c` определяет его. Не помещайте definition внешней изменяемой переменной в header. File-scope `int x;` является tentative definition, а не просто declaration; переносимость не должна зависеть от historical common-symbol extensions.

## Header hygiene и macros

В [counter.h](../src/modules/counter.h) **header guard** предотвращает повторное включение содержимого в пределах одной translation unit. Он не предотвращает дублирование внешней definition между двумя разными units. Header должен быть self-contained: сам включать headers для типов своего API. Implementation включает собственный header первым, чтобы compiler мог проверить согласованность declaration и definition.

Macros — substitution tokens, без обычной проверки function parameters. Скобки вокруг arguments и результата помогают с precedence, но не предотвращают повторное вычисление аргумента. Macro вида `SQUARE(x)` с двумя использованиями `x` опасен для `i++`. Небольшую типизированную операцию часто лучше оформить как `static inline` function: она вычисляет argument один раз и может быть определена в header с internal linkage.

`#if` выбирает текст на preprocessing stage. `if` — control flow C-программы. `#ifdef` проверяет существование macro, а не значение C variable. Для имен macros/header guards выбирайте свой prefix; не занимайте identifiers с reserved leading underscores и standard library names.

## Практика: увидеть промежуточные результаты

Исходники: [main.c](../src/modules/main.c), [counter.c](../src/modules/counter.c), [counter.h](../src/modules/counter.h).

```sh
make stages
./build/12_modules
```

`build/main.i` — preprocessing output (`cc -E`), `build/main.s` — assembly (`cc -S`), `build/modules_main.o` и `build/counter.o` — object files (`cc -c`). Последний шаг сборки использует compiler driver без `-c`, чтобы вызвать linker с нужными runtime libraries. Формат assembly зависит от target architecture.

Ожидаемый вывод: `ids=1,2 calls=2`. В [Makefile](../Makefile) headers перечислены как dependencies: изменение API должно пересобрать зависящие `.o`. Простая команда `cc *.c` для всего проекта здесь неверна, потому что учебные программы имеют разные `main`.

## Упражнения

1. Найдите declaration `counter_next` в `.i` и объясните, почему тело функции из `counter.c` туда не попало.
2. Добавьте `counter_reset` через header и implementation; вызовите из main, проверьте новый ID после reset.
3. Объясните, почему два `#include "counter.h"` в примере не дают duplicate definition.

<details>
<summary>Самопроверка</summary>

`.i` содержит только включённый текст своей unit. Тело другой unit становится доступным linker-у как symbol в `.o`. Header guard пропускает содержимое лишь при первом include в unit; `static inline` definition не создаёт общий external symbol, который конфликтовал бы между units.

</details>

**Книги:** Effective C, глава 9 и глава 10, *Structuring a Simple Program*; Modern C, §§2.2–2.3, 8.1.1, 10.1–10.2, 17.1.
