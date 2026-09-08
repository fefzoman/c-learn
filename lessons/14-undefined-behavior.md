# 14. Undefined behavior, effective type и aliasing

[Назад](13-linker-abi.md) · [Курс](../README.md) · [Далее](15-debugging.md)

**Цель:** находить нарушенный контракт языка до рассуждений о конкретном crash или машинных bytes.

## Разные уровни гарантий

| Категория | Что означает | Пример |
|---|---|---|
| Defined behavior | Язык задаёт требования к результату | Unsigned addition modulo диапазон |
| Implementation-defined behavior | Implementation выбирает и документирует | Signedness простого `char` |
| Unspecified behavior | Разрешено несколько вариантов без обязанности документировать выбор | Порядок независимых function arguments |
| Undefined behavior (UB) | Стандарт не предъявляет требований к поведению | Signed overflow, out-of-bounds dereference |
| Constraint violation | Требуется diagnostic при translation | Недопустимые операнды или конфликтующие declarations в видимой unit |

UB — не exception, который runtime обязан поймать. Возможны crash, правдоподобный вывод, исчезновение ветки после optimization или иное поведение. «Работает при `-O0`» не является доказательством корректности.

Compiler вправе использовать отсутствие UB в корректной программе. Поэтому преобразование signed проверки `x + 1 > x` в true может быть допустимо: при `x == INT_MAX` исходное выражение уже не задаёт корректное поведение. Overflow нужно предотвращать до операции или использовать checked arithmetic.

## Checklist действительного доступа

```mermaid
flowchart TD
    A["pointer expression"] --> B{"живой target?"}
    B -->|"да"| C{"допустимые bounds и alignment?"}
    C -->|"да"| D{"разрешённый access type?"}
    D -->|"да"| E{"initialized value и разрешённая операция?"}
    E -->|"да"| F["доступ соответствует проверенным условиям"]
```

Типичные UB: чтение после `free`, return pointer на завершивший lifetime local, dereference one-past/null pointer, изменение string literal или const-defined object, несоответствие `printf` argument format, unsequenced modifications. Uninitialized automatic scalar не является «случайным нормальным числом»; его значение нельзя использовать как корректный input.

## Effective type и strict aliasing

**Aliasing** — доступ к одному storage через разные expressions/pointers. Это само по себе нормально: два `int *` могут указывать на один `int`. Ограничение **effective type** задаёт, через какие lvalue types допустимо обращаться к stored value.

Для object с declared type effective type задаётся этим declaration. Для storage без declared type от `malloc` важны операции записи и копирования: например, запись через `int *` устанавливает соответствующий type для такого доступа, а `memcpy` из typed object переносит его effective type для предусмотренных правилом последующих accesses. Это не означает, что любой cast создаёт object нового типа.

Список допустимых accesses включает compatible type, соответствующие qualified и signed/unsigned варианты, некоторые aggregate/union случаи и character types. Распространённый aliasing violation: получить `float *` cast-ом из address `int` и прочитать `*p` как float. Достаточного размера и alignment для этого недостаточно. Термин **strict aliasing** обычно обозначает optimization на основе этих правил.

Просмотр representation через `unsigned char *` разрешён. `memcpy` позволяет копировать bytes без misaligned typed access. Но копирование arbitrary bytes в `double` не гарантирует valid representation. В [14_representation.c](../src/14_representation.c) сохранённые bytes **того же корректного double** копируются обратно в другой `double`, поэтому пример не требует знания IEEE layout.

Доступ через typed pointer к bytes из network packet может одновременно нарушить alignment, effective type и size contract. Правильный decoder проверяет длину и явно восстанавливает значения. Cast — conversion expression, не validation входных данных.

## Практика и упражнения

```sh
make build/14_representation
./build/14_representation
```

Ожидается `round trip=1.25`; byte dump зависит от implementation. Намеренные UB-программы запускаются отдельно в следующем уроке.

1. Классифицируйте `UINT_MAX + 1U`, signedness `char`, два независимых arguments и dereference после `free`.
2. Почему проверка `p != NULL` не защищает от use-after-free?
3. Почему `memcpy` не превращает in-memory struct в portable serialization?

<details>
<summary>Самопроверка</summary>

Категории: defined, implementation-defined, unspecified order, undefined behavior. Dangling pointer может не быть null; его target lifetime уже закончился. `memcpy` решает задачу byte copying, а не задаёт type sizes, byte order, семантику padding или внешний формат.

</details>

**Книги:** Effective C, глава 1, *Portability*, главы 2, 4, 6; Modern C, §§12.4–12.7, 15.1, 19.2. Именно Modern C дополняет основной путь подробным объяснением effective types.
