#include <stdio.h>
#include <string.h>

int main(void)
{
    double original = 1.25;
    /* C allows access to any object representation through unsigned char. sizeof includes padding. */
    unsigned char bytes[sizeof original];
    /* memcpy copies bytes without converting the value. Dereferencing an incompatible pointer could cause undefined behavior. */
    memcpy(bytes, &original, sizeof original);
    double restored;
    /* Copying a valid representation of the same type works; arbitrary bytes need not represent a valid double. */
    memcpy(&restored, bytes, sizeof restored);
    printf("round trip=%.2f\n", restored);
    for (size_t i = 0; i < sizeof bytes; ++i) {
        printf("%02x%s", (unsigned int)bytes[i], i + 1 == sizeof bytes ? "\n" : " ");
    }
    return 0;
}
