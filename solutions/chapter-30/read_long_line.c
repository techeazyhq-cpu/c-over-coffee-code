#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PIECE_SIZE 8 /* small on purpose, so the buffer must grow */

/* Reads one line of any length. Returns a heap string without the newline,
   or NULL at end of input or on failure. The caller frees it. */
static char *read_long_line(void)
{
    size_t capacity = PIECE_SIZE;
    size_t length = 0;
    char *line = malloc(capacity);

    if (line == NULL) {
        return NULL;
    }
    line[0] = '\0';

    while (fgets(line + length, (int)(capacity - length), stdin) != NULL) {
        length += strlen(line + length);
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
            return line;
        }
        if (length + 1 == capacity) {
            char *const bigger = realloc(line, capacity * 2);

            if (bigger == NULL) {
                free(line);
                return NULL;
            }
            line = bigger;
            capacity *= 2;
        }
    }
    if (length == 0) {
        free(line);
        return NULL;
    }
    return line; /* last line without a newline */
}

int main(void)
{
    char *line = NULL;

    while ((line = read_long_line()) != NULL) {
        printf("%zu characters: %s\n", strlen(line), line);
        free(line);
    }
    return 0;
}
