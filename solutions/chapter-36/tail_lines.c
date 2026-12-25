#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECIMAL_BASE 10
#define BLOCK_SIZE 4096

/* Way 1: read the whole file into a buffer, then walk back from the end. */
static bool tail_by_reading_all(FILE *const file, const long wanted)
{
    size_t capacity = BLOCK_SIZE;
    size_t size = 0;
    char *text = malloc(capacity);

    if (text == NULL) {
        return false;
    }

    size_t got = fread(text + size, 1, capacity - size, file);

    while (got > 0) {
        size += got;
        if (size == capacity) {
            char *const bigger = realloc(text, capacity * 2);

            if (bigger == NULL) {
                free(text);
                return false;
            }
            text = bigger;
            capacity *= 2;
        }
        got = fread(text + size, 1, capacity - size, file);
    }

    size_t start = size;
    long newlines = 0;

    if (start > 0 && text[start - 1] == '\n') {
        start--;
    }
    while (start > 0 && newlines < wanted) {
        start--;
        if (text[start] == '\n') {
            newlines++;
        }
    }
    if (newlines == wanted && start < size) {
        start++;
    }
    fwrite(text + start, 1, size - start, stdout);
    free(text);
    return true;
}

/* Way 2: seek to the end and read single bytes backwards. */
static bool tail_by_seeking(FILE *const file, const long wanted)
{
    if (wanted <= 0) {
        return true;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        return false;
    }

    const long size = ftell(file);

    if (size < 0) {
        return false;
    }

    /* A newline at the very end ends the last line; it does not start one. */
    long position = size;

    if (position > 0 && fseek(file, position - 1, SEEK_SET) == 0
        && fgetc(file) == '\n') {
        position--;
    }

    long start = 0;
    long newlines = 0;

    while (position > 0) {
        position--;
        if (fseek(file, position, SEEK_SET) != 0) {
            return false;
        }
        if (fgetc(file) == '\n') {
            newlines++;
            if (newlines == wanted) {
                start = position + 1;
                break;
            }
        }
    }
    if (fseek(file, start, SEEK_SET) != 0) {
        return false;
    }

    int letter = fgetc(file);

    while (letter != EOF) {
        putchar(letter);
        letter = fgetc(file);
    }
    return true;
}

int main(const int argc, char *const argv[])
{
    if (argc != 4 || (strcmp(argv[1], "all") != 0
                      && strcmp(argv[1], "seek") != 0)) {
        fprintf(stderr, "usage: %s all|seek file n\n", argv[0]);
        return 2;
    }

    const long wanted = strtol(argv[3], NULL, DECIMAL_BASE);
    FILE *const file = fopen(argv[2], "rb");

    if (file == NULL) {
        perror(argv[2]);
        return 1;
    }

    const bool ok = (strcmp(argv[1], "all") == 0)
                        ? tail_by_reading_all(file, wanted)
                        : tail_by_seeking(file, wanted);

    fclose(file);
    if (!ok) {
        fprintf(stderr, "could not read %s\n", argv[2]);
        return 1;
    }
    return 0;
}
