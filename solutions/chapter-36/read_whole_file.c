#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* Reads the whole file into a new buffer. On success, *text holds the
   letters followed by '\0' and *size their count (without the '\0').
   The caller must free *text. */
static bool read_whole_file(const char path[], char **const text,
                            size_t *const size)
{
    FILE *const file = fopen(path, "rb");

    if (file == NULL) {
        return false;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return false;
    }

    const long end = ftell(file);

    if (end < 0 || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return false;
    }

    const size_t byte_count = (size_t)end;
    char *const buffer = malloc(byte_count + 1);

    if (buffer == NULL) {
        fclose(file);
        return false;
    }

    const size_t got = fread(buffer, 1, byte_count, file);
    const bool read_ok = got == byte_count && !ferror(file);

    fclose(file);
    if (!read_ok) {
        free(buffer);
        return false;
    }
    buffer[byte_count] = '\0';
    *text = buffer;
    *size = byte_count;
    return true;
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file\n", argv[0]);
        return 2;
    }

    char *text = NULL;
    size_t size = 0;

    if (!read_whole_file(argv[1], &text, &size)) {
        fprintf(stderr, "cannot read %s\n", argv[1]);
        return 1;
    }
    printf("read %zu bytes from %s\n", size, argv[1]);
    free(text);
    return 0;
}
