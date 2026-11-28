#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

_Static_assert(CHAR_BIT == 8, "wire format uses octets");

enum Read { READ_OK, READ_END, READ_TRUNCATED, READ_ERROR };

static int write_u32(FILE *fp, uint32_t value)
{
    const unsigned char bytes[] = {
        (unsigned char)(value >> 24), (unsigned char)(value >> 16),
        (unsigned char)(value >> 8), (unsigned char)value,
    };
    return fwrite(bytes, 1, sizeof bytes, fp) == sizeof bytes;
}

static enum Read read_u32(FILE *fp, uint32_t *out)
{
    unsigned char bytes[4];
    size_t count = fread(bytes, 1, sizeof bytes, fp);
    if (count != sizeof bytes) {
        if (ferror(fp)) {
            return READ_ERROR;
        }
        return count == 0 ? READ_END : READ_TRUNCATED;
    }
    *out = ((uint32_t)bytes[0] << 24) | ((uint32_t)bytes[1] << 16) |
           ((uint32_t)bytes[2] << 8) | (uint32_t)bytes[3];
    return READ_OK;
}

int main(void)
{
    FILE *fp = tmpfile();
    if (fp == NULL) {
        perror("tmpfile");
        return EXIT_FAILURE;
    }

    const uint32_t expected = UINT32_C(0x12345678);
    unsigned char bytes[4];
    uint32_t value = 0;
    int ok = write_u32(fp, expected) && fseek(fp, 0, SEEK_SET) == 0 &&
             fread(bytes, 1, sizeof bytes, fp) == sizeof bytes &&
             bytes[0] == 0x12 && bytes[1] == 0x34 &&
             bytes[2] == 0x56 && bytes[3] == 0x78 &&
             fseek(fp, 0, SEEK_SET) == 0 &&
             read_u32(fp, &value) == READ_OK && value == expected &&
             read_u32(fp, &value) == READ_END && value == expected &&
             fseek(fp, 1, SEEK_SET) == 0 &&
             read_u32(fp, &value) == READ_TRUNCATED && value == expected;
    if (fclose(fp) != 0) {
        ok = 0;
    }
    if (!ok) {
        fputs("binary format check failed\n", stderr);
        return EXIT_FAILURE;
    }
    puts("binary format checks passed");
    return EXIT_SUCCESS;
}
