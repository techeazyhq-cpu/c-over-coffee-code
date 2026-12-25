#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_CAPACITY 2

static char *copy_text(const char text[])
{
    const size_t bytes = strlen(text) + 1;
    char *const copy = malloc(bytes);

    if (copy != NULL) {
        memcpy(copy, text, bytes);
    }
    return copy;
}

/* Grows the array of slips to new_capacity. */
static int grow(char ***const words, size_t *const capacity)
{
    char **const bigger = realloc(*words, 2 * *capacity * sizeof *bigger);

    if (bigger == NULL) {
        return 0;
    }
    *words = bigger;
    *capacity *= 2;
    return 1;
}

int main(void)
{
    size_t capacity = START_CAPACITY;
    size_t length = 0;
    char **words = malloc(capacity * sizeof *words);

    if (words == NULL) {
        return 1;
    }
    words[length++] = copy_text("one");
    words[length++] = copy_text("two");

#ifdef WITH_BUG
    char **const last = &words[length - 1]; /* an address into the array */
#else
    const size_t last_index = length - 1; /* an index survives growth */
#endif

    if (!grow(&words, &capacity)) {
        return 1;
    }
    words[length++] = copy_text("three");

#ifdef WITH_BUG
    printf("last was: %s\n", *last); /* stale if the array moved */
#else
    printf("last was: %s\n", words[last_index]);
#endif

    for (size_t index = 0; index < length; index++) {
        free(words[index]);
    }
    free(words);
    return 0;
}
