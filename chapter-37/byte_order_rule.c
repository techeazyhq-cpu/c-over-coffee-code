#include <stdint.h>
#include <stdio.h>

#define PATH "from_other_machine.bin"

int main(void)
{
    /* The bytes a big-endian machine writes for the number 0x01020304:
       the most significant byte comes first. */
    const unsigned char file_bytes[4] = {0x01, 0x02, 0x03, 0x04};
    FILE *const out = fopen(PATH, "wb");

    if (out == NULL) {
        perror(PATH);
        return 1;
    }

    const size_t written = fwrite(file_bytes, 1, sizeof file_bytes, out);

    if (fclose(out) != 0 || written != sizeof file_bytes) {
        return 1;
    }

    uint32_t raw = 0;
    FILE *const in = fopen(PATH, "rb");

    if (in == NULL) {
        perror(PATH);
        return 1;
    }

    const size_t items = fread(&raw, sizeof raw, 1, in);

    fclose(in);
    if (items != 1) {
        return 1;
    }

    /* The same four bytes, read by the rule written in the file format:
       most significant byte first. */
    const uint32_t by_rule = ((uint32_t)file_bytes[0] << 24) |
                             ((uint32_t)file_bytes[1] << 16) |
                             ((uint32_t)file_bytes[2] << 8) |
                             (uint32_t)file_bytes[3];

    printf("fread straight into a uint32_t: 0x%08x\n", (unsigned)raw);
    printf("read by the format's rule:      0x%08x\n", (unsigned)by_rule);
    return 0;
}
