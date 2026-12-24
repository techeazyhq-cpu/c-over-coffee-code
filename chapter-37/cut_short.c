#include <stdio.h>

#define PATH "cut.bin"
#define RECORD_SIZE 8
#define BYTES_WRITTEN 20

int main(void)
{
    unsigned char bytes[BYTES_WRITTEN] = {0};
    FILE *const out = fopen(PATH, "wb");

    if (out == NULL) {
        perror(PATH);
        return 1;
    }
    fwrite(bytes, 1, sizeof bytes, out);
    fclose(out);

    unsigned char record[RECORD_SIZE];
    FILE *const in = fopen(PATH, "rb");

    if (in == NULL) {
        perror(PATH);
        return 1;
    }

    size_t records = 0;

    while (fread(record, RECORD_SIZE, 1, in) == 1) {
        records++;
    }
    printf("file has %d bytes, records of %d bytes: read %zu\n",
           BYTES_WRITTEN, RECORD_SIZE, records);
    printf("leftover problem: feof = %d, ferror = %d\n", feof(in) != 0,
           ferror(in) != 0);
    fclose(in);
    return 0;
}
