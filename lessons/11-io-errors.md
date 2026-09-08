# 11. I/O, parsing и обработка ошибок

[Назад](10-struct-layout.md) · [Курс](../README.md) · [Далее](12-compilation-units.md)

**Цель:** проверять library contracts и освобождать ресурсы на каждом failure path.

## Streams и ownership

`FILE *` — handle на library stream со state: position, buffering, EOF/error indicators. Это не просто pointer на file bytes. `fopen` возвращает stream или NULL; успешному открытию соответствует `fclose`. Потоки `stdin`, `stdout`, `stderr` предоставляет runtime. POSIX file descriptor от `open` — другой API с integer handle, не ISO C `FILE *`.

В Python context manager организует cleanup даже при exception. В C cleanup выполняется явным control flow. Единая метка `cleanup` и `goto cleanup` позволяют иметь один путь освобождения при нескольких ошибках. Это не exception mechanism: функции сами выбирают status conventions и передают failure вверх.

```mermaid
flowchart TD
    A["получить ресурс"] --> B{"успех?"}
    B -->|"нет"| F["return failure"]
    B -->|"да"| C["работа с ресурсом"]
    C --> D["cleanup: fclose / free"]
    D --> E["return status"]
```

В [11_io.c](../src/11_io.c) используется `tmpfile`: временный файл закрывается и удаляется средой при `fclose`. После записи проверяем `fflush`, затем меняем position через `fseek` перед чтением update stream. Правила переключения read/write важны; произвольное чередование операций без нужной синхронизации неверно. Не вызывайте `fflush(stdin)` как portable способ очистки ввода.

## EOF приходит после попытки чтения

`fgetc` возвращает **int**, чтобы представлять прочитанный unsigned character и sentinel `EOF` на обычных целевых платформах курса. Сохранять результат сразу в `char` неправильно: можно потерять возможность различать EOF и byte value.

Цикл должен зависеть от результата чтения: `(ch = fgetc(stream)) != EOF`. После остановки проверяем `ferror(stream)`: EOF return означает как конец input, так и error. `feof` — indicator уже обнаруженного конца, а не прогноз следующего чтения. Pattern `while (!feof(stream))` часто обрабатывает данные лишний раз.

Для строк `fgets` читает ограниченный fragment и сохраняет newline, если он поместился. Отсутствие newline может означать слишком длинную строку или последнюю строку без newline: API должен выбрать обработку. `fread`/`fwrite` возвращают число полностью обработанных elements; проверяйте short reads/writes. `fclose` тоже может сообщить о неудаче записи buffered data.

## Parsing вместо молчаливого преобразования

`atoi` не позволяет надёжно различать корректный ноль, мусор и range error. [parse.c](../src/project/parse.c) использует `strtol` с base 10:

1. Сбрасывает `errno = 0` перед вызовом.
2. Проверяет `end == text`: не прочитано ни одной цифры.
3. Проверяет `ERANGE` и попадание `long` в `INT_MIN…INT_MAX`.
4. Пропускает разрешённые trailing whitespace и требует terminator.
5. Только после успешных проверок записывает output.

`errno` не является универсальным индикатором успеха любой функции: проверять его нужно по контракту конкретного API, рядом с вызовом. Функции могут оставлять прежнее значение. `perror` полезен лишь когда ошибка действительно отражена в `errno`; у других APIs error code может возвращаться напрямую.

## Практика

```sh
make build/11_io build/18_numbers
./build/11_io
./build/18_numbers 3 -2 10
./build/18_numbers 12x
```

Первый пример выдаёт `lines=2, eof=1`. CLI для `12x` пишет diagnostic в stderr и завершается с failure. Устройство CLI будет полностью разобрано в уроке 18.

1. Для parser перечислите поведение `"0"`, `""`, `"  -42  "`, `"1 2"`, очень длинного числа.
2. Объясните, почему `assert(fclose(stream) == 0)` не подходит для обязательного закрытия файла.
3. Спроектируйте API чтения строки, который отличает EOF, error и превышение length limit.

<details>
<summary>Самопроверка</summary>

Принимаются `0` и whitespace вокруг −42. Остальные inputs отвергаются; output parameter сохраняет прежнее значение. При `NDEBUG` expression внутри `assert` не выполняется, поэтому ресурс останется незакрытым. Используйте отдельный вызов, затем проверку.

</details>

**Книги:** Effective C, глава 8; Modern C, §§8.1.3, 8.4–8.5, 14.1–14.2, 15.6.
