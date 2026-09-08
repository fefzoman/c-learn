#include <stdio.h>
#include <string.h>

int main(void)
{
    double original = 1.25;
    unsigned char bytes[sizeof original];
    memcpy(bytes, &original, sizeof original);
    double restored;
    memcpy(&restored, bytes, sizeof restored);
    printf("round trip=%.2f\n", restored);
    for (size_t i = 0; i < sizeof bytes; ++i) {
        printf("%02x%s", (unsigned int)bytes[i], i + 1 == sizeof bytes ? "\n" : " ");
    }
    return 0;
}
