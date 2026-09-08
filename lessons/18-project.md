# 18. Проект: numbers CLI с dynamic array

[Назад](17-callbacks-qualifiers.md) · [Курс](../README.md) · [Далее](19-threads-atomics.md)

**Цель:** объяснить полную программу, затем расширить её без нарушения memory и API contracts. Готовая базовая реализация позволяет сверяться с работающим кодом; упражнения выполняйте самостоятельно в `src`.

## Задача и интерфейс

CLI принимает decimal integers, сортирует их и печатает count, min, max и последовательность. Нужен хотя бы один argument. Для malformed input и resource failure программа выдаёт failure status и освобождает allocation. Whitespace вокруг одного argument разрешён, мусор после числа — нет. В этой версии input берётся из `argv`; чтение файла — ваше итоговое расширение.

```sh
make build/18_numbers
./build/18_numbers 3 -2 3 10 0
```

```text
count=5 min=-2 max=10
-2 0 3 3 10
```

`argv` — array pointers на strings, предоставленный средой. Программа заимствует эти strings; освобождать их как свои allocations не нужно. `argc` включает имя/первый element программы, поэтому данные начинаются с index 1.

## Modules и contracts

| Файл | Ответственность |
|---|---|
| [parse.h](../src/project/parse.h), [parse.c](../src/project/parse.c) | Validated conversion в `int`; failure не меняет output |
| [intvec.h](../src/project/intvec.h), [intvec.c](../src/project/intvec.c) | Ownership allocation, рост, destroy |
| [main.c](../src/project/main.c) | CLI, orchestration, diagnostics, sort и cleanup |
| [test_project.c](../src/project/test_project.c) | Boundary cases parser и preservation данных при росте |

```mermaid
flowchart TD
    A["argv: borrowed strings"] --> P["parse_int"]
    P -->|"valid int"| V["intvec_push"]
    V --> H["data: owned heap allocation"]
    V --> S["qsort и output"]
    P -->|"failure"| C["cleanup"]
    V -->|"failure"| C
    S --> C
    C --> D["intvec_destroy: free + empty state"]
```

## Invariants vector

`IntVec` содержит `data`, `len`, `cap`. Важны одновременно все условия:

- `len <= cap`; elements `[0, len)` initialized.
- `cap == 0` тогда и только тогда, когда `data == NULL`.
- Живой allocation вмещает `cap` elements, размер не переполнился.
- Один owner вызывает destroy; shallow copy владельца запрещена контрактом.
- Pointers на elements не сохраняются через потенциальный рост.

При `len == cap` capacity растёт примерно вдвое с проверками. Геометрический рост даёт amortized O(1) append в обычной модели стоимости копирования, хотя конкретный append может стоить O(n). Удвоение и умножение на element size проверяются до выполнения. `realloc` пишет во temporary pointer, затем fields обновляются только после success. Поэтому failure сохраняет прежний vector.

Destroy вызывает `free`, затем assignment `(IntVec){0}` восстанавливает пустой invariant. Повторный destroy допустим для этого API. Он не делает уже отданные borrowed pointers безопасными и не исправляет копии owner struct.

API предполагает non-NULL pointer на правильно initialized vector; эта precondition записана в header. Не каждая функция обязана терпеть произвольно повреждённое состояние. `parse_int` аналогично требует валидную NUL-terminated строку и output pointer.

## Проверка и её границы

```sh
make check
make check-sanitize
```

Проверяются empty/malformed/overflowing input, `INT_MIN`/`INT_MAX`, unchanged output на failure, тысяча append через несколько growth boundaries, сохранность каждого element, повторный destroy и повторное использование. CLI tests проверяют сортировку, дубликаты, отрицательные значения и cleanup после ошибки среди arguments.

Allocation failure **не инъецируется** в текущем наборе: соответствующие paths разобраны по коду, но не подтверждены forced-failure test. Реальные I/O errors и все platform ABIs тоже не покрываются этим запуском. Если добавите allocator wrapper с контролируемым failure, можно проверить сохранение старого vector экспериментально.

## Самостоятельное расширение

1. Добавьте `intvec_reserve` и тест сохранения values после увеличения capacity. Не меняйте len внутри reserve.
2. Добавьте чтение одного integer на строку из файла. Выберите documented line-length limit либо dynamic buffer. Различайте EOF, read error, слишком длинную строку и invalid number; закрывайте stream на всех путях.
3. Добавьте checked sum. Проверьте positive и negative overflow; не вычисляйте signed сумму до range check.
4. Скройте vector за opaque type, если хотите попрактиковать API/ABI. Сравните удобство explicit initialization и пары create/destroy.

<details>
<summary>Критерий самопроверки</summary>

Вы можете объяснить каждый `sizeof`, lifetime каждого pointer, owner каждого allocation, каждую precondition и failure path. Новые input scenarios имеют ожидаемые outputs/statuses, existing checks проходят, sanitized запуск не сообщает ошибок. Для файлов обязательны cases: пустой файл, последняя строка без newline, invalid строка после нескольких valid и слишком длинная строка.

</details>

**Книги:** Effective C, главы 6, 8, 10–11; Modern C, §§10.1, 13.1.1–13.1.2, 14.1, 15.6, 16.4. Реализация проекта создана специально для курса.
