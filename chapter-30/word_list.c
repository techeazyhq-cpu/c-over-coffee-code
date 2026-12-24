#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_CAPACITY 2
#define WORD_BYTES 64
#define SCAN_FORMAT "%63s"

/* Returns a heap copy of text, or NULL if there is no room. */
static char *copy_text(const char text[])
{
    const size_t bytes = strlen(text) + 1;
    char *const copy = malloc(bytes);

    if (copy != NULL) {
        memcpy(copy, text, bytes);
    }
    return copy;
}

/* Frees every word, then the array of slips itself. */
static void release_words(char **const words, const size_t length)
{
    for (size_t index = 0; index < length; index++) {
        free(words[index]);
    }
    free(words);
}

int main(void)
{
    size_t length = 0;
    size_t capacity = START_CAPACITY;
    char **words = malloc(capacity * sizeof *words);
    char word[WORD_BYTES];

    if (words == NULL) {
        return 1;
    }

    while (scanf(SCAN_FORMAT, word) == 1) {
        if (length == capacity) {
            char **const bigger = realloc(words, 2 * capacity * sizeof *bigger);

            if (bigger == NULL) {
                release_words(words, length);
                return 1;
            }
            words = bigger;
            capacity *= 2;
        }

        words[length] = copy_text(word);
        if (words[length] == NULL) {
            release_words(words, length);
            return 1;
        }
        length++;
    }

    printf("%zu words, room for %zu\n", length, capacity);
    for (size_t index = 0; index < length; index++) {
        printf("%zu: %s\n", index + 1, words[index]);
    }

    release_words(words, length);
    return 0;
}
