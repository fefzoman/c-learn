# 13. Linker, libraries и ABI

[Назад](12-compilation-units.md) · [Курс](../README.md) · [Далее](14-undefined-behavior.md)

**Цель:** объяснить symbol resolution и понимать, почему одинаковое имя функции не гарантирует binary compatibility.

## Что делает linker

Object file содержит machine code/data, symbols и relocation information. Для вызова `counter_next` compiler может сгенерировать ссылку на ещё неизвестное расположение функции. **Linker** объединяет inputs, разрешает symbol references и применяет relocations, формируя executable или library.

**External linkage** связывает declarations одной entity между translation units. **Internal linkage**, обычно file-scope `static`, ограничивает такую связь одной unit. У обычного local identifier linkage нет. Local `static` определяет storage duration, а file-scope `static` одновременно влияет на linkage — значение keyword зависит от контекста.

```mermaid
flowchart LR
    M["main.o: needs counter_next"] --> L{"symbol resolution"}
    C["counter.o: defines counter_next"] --> L
    L --> E["resolved executable"]
    X["нет definition"] --> U["undefined symbol diagnostic"]
    Y["две external definitions"] --> D["duplicate symbol diagnostic"]
```

Linker error отличается от runtime undefined behavior: сообщение `undefined symbol` означает неразрешённую ссылку при сборке. Обычный C linker, как правило, не сверяет полные function types между units. Несогласованные signatures могут успешно связаться и привести к UB при вызове. LTO иногда помогает с diagnostics, но общий header остаётся необходимым.

## API и ABI

**API** описывает исходный интерфейс: declarations, semantics, ownership и error contracts. **ABI (Application Binary Interface)** описывает binary взаимодействие: передачу arguments через registers/stack, return values, размеры и alignment типов, struct layout, symbol conventions и другое для target platform.

Например, caller и callee должны одинаково понимать, передаётся ли struct в registers или через storage. Изменение member order или calling convention может сломать совместимость уже собранных файлов. Даже при одном ISA operating systems могут иметь разные ABI. Для AArch64 существует [официальная спецификация AAPCS64](https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst); у платформ могут быть дополнительные правила.

Практические data models: LP64 обычно имеет 32-bit `int`, 64-bit `long` и pointers; LLP64 — 32-bit `int` и `long`, 64-bit pointers. Это conventions, не вывод из слова «64-bit» и не общая гарантия ISO C. [13_abi.c](../src/13_abi.c) измеряет фактические размеры и показывает передачу struct by value.

В Python FFI, например `ctypes`, вы обязаны согласовать types, struct layout и ownership с ABI библиотеки. Неправильный prototype здесь также способен повредить выполнение. Сериализация данных требует собственного формата и не сводится к ABI.

## Libraries и opaque types

**Static library** (`.a` на Unix-like системах) — archive object files; linker выбирает нужные members. Порядок archive относительно использующих его inputs важен для ряда linkers. **Shared library** (`.so` на Linux, `.dylib` на macOS) разрешает часть связывания через dynamic loader; нужны совместимость ABI и доступность library во время запуска. `#include` не выполняет ни static, ни dynamic linking.

Для стабильного API полезен **opaque type**: header объявляет `struct Counter;` и функции с `struct Counter *`, а полное определение скрыто в `.c`. Клиент может хранить pointer, но не знает `sizeof(struct Counter)` и не обращается к members. Пара `create/destroy` закрепляет ownership и позволяет менять внутреннее layout без его раскрытия клиенту.

## Практика

```sh
make build/12_modules build/13_abi
nm build/counter.o
ar rcs build/libcounter.a build/counter.o
cc build/modules_main.o build/libcounter.a -o build/modules_archive
./build/modules_archive
./build/13_abi
```

`nm` должен показать определение `counter_next`; на macOS у symbol может быть leading underscore. Для controlled linker failure выполните `cc build/modules_main.o -o build/modules_missing`: отсутствие `counter.o` / library должно дать nonzero status и unresolved symbols. Этот шаг намеренно не создаёт рабочую программу.

1. Найдите external symbols и local `current` в object file; exact notation зависит от `nm`.
2. Спроектируйте header opaque counter: кто выделяет и освобождает object?
3. Объясните, почему header guard не исправляет multiple definitions внешней функции.

<details>
<summary>Самопроверка</summary>

Клиент вызывает `counter_create`, получает owner handle и позже передаёт его в `counter_destroy`. Header guard действует только внутри unit, а конфликт возникает между units. `static` может скрыть symbol, но механически добавлять его вместо правильного разделения API/implementation не следует.

</details>

**Книги:** Effective C, глава 10, *Opaque Types*, *Executables*, *Linkage*, *Building the Code*; Modern C, §§10.1, 13.2–13.3. ABI расширен отдельной практикой, потому что он явно нужен в программе курса.
