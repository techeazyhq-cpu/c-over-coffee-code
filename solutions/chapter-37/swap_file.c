#include <stdio.h>

#include "int_tools.h"

/* Reads 32-bit little-endian numbers and writes them most significant
   byte first (a big-endian copy). Running it twice gives the original. */
int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s IN OUT\n", argv[0]);
        return 2;
    }

    FILE *const in = fopen(argv[1], "rb");

    if (in == NULL) {
        perror(argv[1]);
        return 1;
    }

    FILE *const out = fopen(argv[2], "wb");

    if (out == NULL) {
        perror(argv[2]);
        fclose(in);
        return 1;
    }

    unsigned char bytes[U32_SIZE];
    int ok = 1;
    size_t got = fread(bytes, 1, sizeof bytes, in);

    while (ok && got == sizeof bytes) {
        put_u32(bytes, reverse_u32(get_u32(bytes)));
        ok = fwrite(bytes, 1, sizeof bytes, out) == sizeof bytes;
        got = fread(bytes, 1, sizeof bytes, in);
    }
    ok = ok && !ferror(in) && got == 0;
    ok = (fclose(out) == 0) && ok;
    fclose(in);
    if (!ok) {
        fprintf(stderr, "swap failed (stray bytes at the end or an error)\n");
        return 1;
    }
    return 0;
}
