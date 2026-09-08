# 01. Модель C и инструменты

[Курс](../README.md) · [Далее: числа](02-numbers.md)

**Цель:** собрать программу и объяснить, что именно гарантируют язык, compiler и runtime. Предварительно нужен только опыт Python.

## От Python к C

В Python присваивание обычно связывает имя с объектом; тип принадлежит объекту. В C объявление `int count = 3` создаёт object определённого типа, а присваивание меняет его значение. Тип задаёт допустимые операции, диапазон и требования к storage. Тип C `int` не расширяется автоматически при больших числах.

C описывает **abstract machine**: объекты, вычисления и наблюдаемое поведение программы. Compiler переводит эту модель в инструкции целевой платформы. Он может убрать переменную, выполнить вычисление заранее или держать значение в register, если это сохраняет требуемое поведение корректной программы. Поэтому рисунок памяти — модель для рассуждений, а не гарантия буквального расположения всех переменных.

**Hosted implementation** предоставляет обычную среду с `main` и standard library. **Freestanding implementation**, например firmware, имеет другой набор обязательных возможностей и может начинаться не с `main`. Курс работает с hosted программами.

```mermaid
flowchart LR
    A["source .c + headers"] --> B["preprocessor"]
    B --> C["compiler"]
    C --> D["object file .o"]
    D --> E["linker + libraries"]
    E --> F["executable"]
    F --> G["loader + runtime"]
```

В этой схеме assembly stage скрыт внутри перехода к `.o`; подробно разберём его в уроке 12. `#include <stdio.h>` даёт declarations функций I/O, а их реализацию предоставляет standard library. Header не является аналогом выполняемого Python `import`.

## Практика

Откройте [01_intro.c](../src/01_intro.c). `int main(void)` — функция без параметров, возвращающая process status. Ноль / `EXIT_SUCCESS` означает успешное завершение; `EXIT_FAILURE` — неуспешное. Это отдельный канал от текста в stdout.

```sh
make build/01_intro
./build/01_intro
echo $?
```

Сначала появятся `step=0`, `step=1`, `step=2`; размер `int` зависит от implementation. В C17 значение `__STDC_VERSION__` равно `201710L`. `printf` использует format string: `%d` соответствует `int`, `%zu` — `size_t`, `%ld` — `long`. Неправильный format specifier может приводить к undefined behavior, а не к Python `TypeError`.

В Makefile `-std=c17` выбирает язык, `-Wall -Wextra -Wpedantic` включают группы warnings, `-g` добавляет debug information, `-O0` упрощает наблюдение шагов. Ни один набор warnings не доказывает корректность программы. При ручной сборке этого файла используйте ту же основу:

```sh
cc -std=c17 -Wall -Wextra -Wpedantic -O0 -g src/01_intro.c -o build/intro_manual
```

## Упражнения

1. Измените `count` на 0, затем на 5. Объясните число итераций без запуска.
2. Верните `EXIT_FAILURE` и сравните stdout с `echo $?`. Восстановите исходный код после опыта.
3. Уберите `;` после объявления. Определите, на каком этапе обнаружена ошибка и почему executable не обновился.

<details>
<summary>Самопроверка</summary>

При `count=0` тело цикла не выполняется. Exit status не зависит от того, что успел напечатать код. Пропущенная `;` вызывает diagnostic при compilation, ещё до linker. Если после ошибки запустить существующий executable, он может оказаться старой сборкой.

</details>

**Дальше из книги:** Effective C, глава 1, *Compiling and Running a Program*, *Portability*. Ссылки на оригинал — в [карте книги](book-map.md).
