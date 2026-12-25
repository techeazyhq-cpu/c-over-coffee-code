#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_CAPACITY 2
#define SCAN_FORMAT "%63s"
#define WORD_BYTES 64

static char *copy_text(const char text[])
{
    const size_t bytes = strlen(text) + 1;
    char *const copy = malloc(bytes);

    if (copy != NULL) {
        memcpy(copy, text, bytes);
    }
    return copy;
}

static void release_words(char **const words, const size_t length)
{
    for (size_t index = 0; index < length; index++) {
        free(words[index]);
    }
    free(words);
}

/* qsort hands us pointers to the slots, so each one is a char *const *. */
static int compare_words(const void *const first, const void *const second)
{
    const char *const *const left = first;
    const char *const *const right = second;

    return strcmp(*left, *right);
}

/* One heap string with all words joined by a space. Caller frees it. */
static char *join_words(char *const words[], const size_t length)
{
    size_t total = 1; /* the zero at the end */

    for (size_t index = 0; index < length; index++) {
        total += strlen(words[index]) + 1;
    }

    char *const joined = malloc(total);

    if (joined == NULL) {
        return NULL;
    }

    char *position = joined;

    for (size_t index = 0; index < length; index++) {
        const size_t word_length = strlen(words[index]);

        memcpy(position, words[index], word_length);
        position += word_length;
        if (index + 1 < length) {
            *position = ' ';
            position++;
        }
    }
    *position = '\0';
    return joined;
}

int main(const int argc, const char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file\n", argv[0]);
        return 1;
    }

    FILE *const input = fopen(argv[1], "r");

    if (input == NULL) {
        perror(argv[1]);
        return 1;
    }

    size_t length = 0;
    size_t capacity = START_CAPACITY;
    size_t growths = 0;
    char **words = malloc(capacity * sizeof *words);
    char word[WORD_BYTES];

    if (words == NULL) {
        fclose(input);
        return 1;
    }
    while (fscanf(input, SCAN_FORMAT, word) == 1) {
        if (length == capacity) {
            char **const bigger = realloc(words, 2 * capacity * sizeof *bigger);

            if (bigger == NULL) {
                release_words(words, length);
                fclose(input);
                return 1;
            }
            words = bigger;
            capacity *= 2;
            growths++;
        }
        words[length] = copy_text(word);
        if (words[length] == NULL) {
            release_words(words, length);
            fclose(input);
            return 1;
        }
        length++;
    }
    fclose(input);

    printf("%zu words, room for %zu, the list grew %zu times\n", length,
           capacity, growths);

    qsort(words, length, sizeof *words, compare_words);

    char *const joined = join_words(words, length);

    if (joined != NULL) {
        printf("sorted: %s\n", joined);
    }
    free(joined);
    release_words(words, length);
    return 0;
}
