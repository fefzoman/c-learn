# Глоссарий

[Курс](../README.md) · [Карта книг](book-map.md)

Определения краткие; точные ограничения и примеры находятся в связанных уроках.

| English term | Значение | Урок |
|---|---|---|
| abstract machine | Модель исполнения C, чьи требования обязан сохранять compiler | [01](01-model-and-tools.md) |
| object | Область data storage, способная представлять значения | [04](04-objects-addresses.md) |
| object representation | Bytes/bits, которыми представлено значение object, включая возможный padding | [02](02-numbers.md), [14](14-undefined-behavior.md) |
| address | Положение объекта в модели памяти; на обычной ОС — в virtual address space процесса | [04](04-objects-addresses.md) |
| pointer | Значение pointer type, которое может ссылаться на object/function, быть one-past или null; variable, хранящая его, сама является object | [05](05-pointers.md) |
| dereference / indirection | Операция `*p`, обозначающая target pointer; её допустимость требует выполнения memory contracts | [05](05-pointers.md) |
| null pointer | Pointer value, не указывающее на object/function; непригодно для dereference | [05](05-pointers.md) |
| lvalue | Expression, обозначающее object; modifiable lvalue допускает запись | [05](05-pointers.md) |
| sizeof | Operator размера в C bytes, возвращающий `size_t` | [04](04-objects-addresses.md) |
| alignment | Требования к допустимому началу storage object определённого типа | [10](10-struct-layout.md) |
| padding | Дополнительные bits/bytes object representation, не являющиеся обычными value fields | [02](02-numbers.md), [10](10-struct-layout.md) |
| endianness | Порядок bytes в representation многобайтового значения | [02](02-numbers.md), [04](04-objects-addresses.md) |
| two's complement | Representation signed integers через отрицательный вес старшего bit | [02](02-numbers.md) |
| integer promotions | Приведение малых integer types к `int` либо `unsigned int` по правилам языка | [02](02-numbers.md) |
| usual arithmetic conversions | Выбор общего arithmetic type для operands операции | [02](02-numbers.md) |
| overflow / wraparound | Непредставимость mathematical result / modular arithmetic unsigned types | [02](02-numbers.md) |
| side effect | Изменение state, например запись в object или I/O | [03](03-expressions.md) |
| sequencing | Гарантии упорядоченности evaluations и side effects | [03](03-expressions.md) |
| array | Непрерывный набор elements одного типа с bounds, заданными его размером | [06](06-arrays.md) |
| array decay | Преобразование array expression в pointer на первый element в большинстве contexts | [06](06-arrays.md) |
| one-past pointer | Допустимая граница сразу после последнего array element; dereference запрещён | [06](06-arrays.md) |
| pointer arithmetic | Смещение по elements pointed-to type в разрешённых пределах | [06](06-arrays.md) |
| scope | Область исходного кода, где виден identifier | [07](07-lifetime.md) |
| storage duration | Категория продолжительности storage: automatic, static, thread, allocated | [07](07-lifetime.md) |
| object lifetime | Интервал выполнения, когда object существует | [07](07-lifetime.md) |
| stack | Типичный механизм хранения состояния calls; физически не предписан ISO C | [07](07-lifetime.md) |
| stack frame | Состояние конкретного function call в обычной модели stack/ABI | [07](07-lifetime.md) |
| heap | Распространённое название механизма/области dynamic allocation | [07](07-lifetime.md), [08](08-allocation.md) |
| ownership | Договорённость, кто отвечает за lifetime и освобождение ресурса | [08](08-allocation.md) |
| borrowed pointer | Временный доступ к чужому object без передачи обязанности его освобождать | [08](08-allocation.md) |
| dangling pointer | Pointer, target lifetime которого завершился | [08](08-allocation.md) |
| memory leak | Allocation остаётся живым, но больше не будет освобождён | [08](08-allocation.md) |
| NUL terminator | Нулевой character, завершающий C string; отличается от null pointer | [09](09-strings.md) |
| capacity / length | Вместимость storage / число логических elements; для string также нужен terminator | [09](09-strings.md), [18](18-project.md) |
| struct | Aggregate из именованных members, размещённых в declaration order | [10](10-struct-layout.md) |
| tagged union | Union storage плюс tag, определяющий используемый variant | [10](10-struct-layout.md) |
| shallow copy | Копирование pointer values без клонирования их targets | [10](10-struct-layout.md) |
| compound literal | Unnamed object, задаваемый формой `(Type){initializer}` | [10](10-struct-layout.md) |
| flexible array member | Последний incomplete array member struct для переменного payload | [10](10-struct-layout.md) |
| declaration / definition | Сообщение о name/type / определение самой entity, например function body | [12](12-compilation-units.md) |
| preprocessor | Обработка includes, macros и conditional text до основной translation | [12](12-compilation-units.md) |
| compilation unit / translation unit | Единица отдельной translation после preprocessing | [12](12-compilation-units.md) |
| linkage | Правила отождествления declarations одной entity в разных местах | [13](13-linker-abi.md) |
| linker | Инструмент symbol resolution и объединения object files/libraries | [13](13-linker-abi.md) |
| relocation | Информация/операция корректировки references при размещении code/data | [13](13-linker-abi.md) |
| ABI | Binary conventions вызовов, data layout и взаимодействия собранных компонентов | [13](13-linker-abi.md) |
| opaque type | Type со скрытым определением, используемый клиентом через pointers/API | [13](13-linker-abi.md) |
| undefined behavior | Поведение, к которому стандарт не предъявляет требований | [14](14-undefined-behavior.md) |
| effective type | Type, определяющий допустимые способы доступа к stored value по правилам C | [14](14-undefined-behavior.md) |
| aliasing | Несколько access paths к одному storage | [14](14-undefined-behavior.md) |
| sanitizer | Runtime instrumentation для обнаружения выбранных классов ошибок | [15](15-debugging.md) |
| callback | Передаваемая функция, вызываемая другим компонентом | [17](17-callbacks-qualifiers.md) |
| restrict | Promise об access paths для определённого выполнения block | [17](17-callbacks-qualifiers.md) |
| volatile | Qualifier особых accesses; не замена interthread synchronization | [17](17-callbacks-qualifiers.md) |
| invariant | Условие корректного состояния, сохраняемое операциями API | [18](18-project.md) |
| data race | Неупорядоченные conflicting interthread accesses с non-atomic участием; UB в C | [19](19-threads-atomics.md) |
| happens-before | Отношение упорядочивания, необходимое для рассуждений о межпоточном доступе | [19](19-threads-atomics.md) |
| atomic operation | Неделимая операция по правилам atomic type и выбранного memory order | [19](19-threads-atomics.md) |
| mutex | Примитив взаимного исключения для согласованной защиты critical sections | [19](19-threads-atomics.md) |
