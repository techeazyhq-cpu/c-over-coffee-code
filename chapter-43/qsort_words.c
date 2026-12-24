#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_COUNT 5

/* Each element is a "const char *", so we receive a pointer to one. */
static int compare_words(const void *const first, const void *const second)
{
    const char *const *const left = first;
    const char *const *const right = second;

    return strcmp(*left, *right);
}

int main(void)
{
    const char *words[WORD_COUNT] = {
        "mocha", "latte", "espresso", "cappuccino", "americano",
    };

    qsort(words, WORD_COUNT, sizeof words[0], compare_words);
    for (size_t i = 0; i < WORD_COUNT; i++) {
        puts(words[i]);
    }
    return EXIT_SUCCESS;
}
