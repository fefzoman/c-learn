#include <stdio.h>
#include <string.h>

int main(void)
{
    double original = 1.25;
    /* C разрешает доступ к представлению любого объекта через unsigned char; sizeof учитывает и заполнение. */
    unsigned char bytes[sizeof original];
    /* memcpy копирует байты без преобразования значения; несовместимое разыменование через другой тип могло бы дать UB. */
    memcpy(bytes, &original, sizeof original);
    double restored;
    /* Корректность обеспечена копированием представления того же типа; произвольные байты не обязаны задавать допустимый double. */
    memcpy(&restored, bytes, sizeof restored);
    printf("round trip=%.2f\n", restored);
    for (size_t i = 0; i < sizeof bytes; ++i) {
        printf("%02x%s", (unsigned int)bytes[i], i + 1 == sizeof bytes ? "\n" : " ");
    }
    return 0;
}
