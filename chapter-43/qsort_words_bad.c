#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_COUNT 5

int main(void)
{
    const char *words[WORD_COUNT] = {
        "mocha", "latte", "espresso", "cappuccino", "americano",
    };

    /* WRONG: strcmp expects the text, but qsort hands it the slot. */
    qsort(words, WORD_COUNT, sizeof words[0], strcmp);
    for (size_t i = 0; i < WORD_COUNT; i++) {
        puts(words[i]);
    }
    return EXIT_SUCCESS;
}
