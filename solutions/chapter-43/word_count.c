/* Exercise 35: read words from a file, sort them, print each different word
   once with its count. Words are letters and digits; case is kept. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_SIZE 32
#define FIRST_CAPACITY 16

typedef struct {
    char **words;
    size_t count;
    size_t capacity;
} word_list_t;

static char *copy_text(const char text[])
{
    const size_t size = strlen(text) + 1;
    char *const copy = malloc(size);

    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

static int add_word(word_list_t *const list, const char word[])
{
    if (list->count == list->capacity) {
        const size_t new_capacity =
            (list->capacity == 0) ? FIRST_CAPACITY : list->capacity * 2;
        char **const bigger = realloc(list->words, new_capacity * sizeof *bigger);

        if (bigger == NULL) {
            return 0;
        }
        list->words = bigger;
        list->capacity = new_capacity;
    }
    char *const copy = copy_text(word);

    if (copy == NULL) {
        return 0;
    }
    list->words[list->count++] = copy;
    return 1;
}

static void free_words(word_list_t *const list)
{
    for (size_t i = 0; i < list->count; i++) {
        free(list->words[i]);
    }
    free(list->words);
    list->words = NULL;
    list->count = 0;
    list->capacity = 0;
}

/* The items are char *, so each slot holds a char *, and the compare function
   receives pointers to those slots: const char *const *. */
static int compare_words(const void *const first, const void *const second)
{
    const char *const left = *(const char *const *)first;
    const char *const right = *(const char *const *)second;

    return strcmp(left, right);
}

static int read_words(FILE *const input, word_list_t *const list)
{
    char word[WORD_SIZE];
    size_t length = 0;
    int letter = 0;

    while ((letter = fgetc(input)) != EOF) {
        if (isalnum((unsigned char)letter)) {
            if (length + 1 < sizeof word) {
                word[length++] = (char)letter;     /* extra letters are cut */
            }
        } else if (length > 0) {
            word[length] = '\0';
            if (!add_word(list, word)) {
                return 0;
            }
            length = 0;
        }
    }
    if (length > 0) {
        word[length] = '\0';
        return add_word(list, word);
    }
    return 1;
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *const input = fopen(argv[1], "r");

    if (input == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    word_list_t list = { NULL, 0, 0 };
    const int read_ok = read_words(input, &list);

    fclose(input);
    if (!read_ok) {
        fprintf(stderr, "%s: out of memory\n", argv[0]);
        free_words(&list);
        return EXIT_FAILURE;
    }

    if (list.count > 1) {                  /* qsort(NULL, 0, ...) is not allowed */
        qsort(list.words, list.count, sizeof list.words[0], compare_words);
    }
    for (size_t i = 0; i < list.count;) {
        size_t run = 1;

        while (i + run < list.count && strcmp(list.words[i], list.words[i + run]) == 0) {
            run++;
        }
        printf("%-12s %zu\n", list.words[i], run);
        i += run;
    }
    free_words(&list);
    return EXIT_SUCCESS;
}
