#include <ctype.h>
#include <stdio.h>

#define BYTES_PER_LINE 16
#define GROUP_SIZE 8

/* Prints one line: offset, the bytes in hex, and the bytes as letters. */
static void print_line(const unsigned long offset,
                       const unsigned char bytes[], const size_t used)
{
    printf("%08lx  ", offset);
    for (size_t i = 0; i < BYTES_PER_LINE; i++) {
        if (i < used) {
            printf("%02x ", bytes[i]);
        } else {
            printf("   ");
        }
        if (i == GROUP_SIZE - 1) {
            printf(" ");
        }
    }
    printf(" |");
    for (size_t i = 0; i < used; i++) {
        putchar(isprint(bytes[i]) ? bytes[i] : '.');
    }
    printf("|\n");
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "rb");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    unsigned char bytes[BYTES_PER_LINE];
    unsigned long offset = 0;
    size_t used = 0;

    while ((used = fread(bytes, 1, sizeof bytes, file)) > 0) {
        print_line(offset, bytes, used);
        offset += used;
    }
    printf("%08lx\n", offset);
    fclose(file);
    return 0;
}
