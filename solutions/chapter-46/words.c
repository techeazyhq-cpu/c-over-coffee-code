#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Each of these lists ends with a NULL pointer: the sentinel. */

/* The first of the longest words. The list has at least one word. */
__attribute__((sentinel))
static const char *longest_word(const char first[], ...)
{
    const char *longest = first;
    va_list words;
    va_start(words, first);

    const char *word = va_arg(words, const char *);
    while (word != NULL) {
        if (strlen(word) > strlen(longest)) {
            longest = word;
        }
        word = va_arg(words, const char *);
    }
    va_end(words);
    return longest;
}

/* Prints the words with the separator between them (not after the last). */
__attribute__((sentinel))
static void print_all(const char separator[], ...)
{
    va_list words;
    va_start(words, separator);

    const char *word = va_arg(words, const char *);
    int printed = 0;
    while (word != NULL) {
        if (printed > 0) {
            fputs(separator, stdout);
        }
        fputs(word, stdout);
        printed++;
        word = va_arg(words, const char *);
    }
    putchar('\n');
    va_end(words);
}

/* Counts the strings before the NULL. The list has at least one string. */
__attribute__((sentinel))
static int count_args(const char first[], ...)
{
    (void)first;
    int count = 1;
    va_list words;
    va_start(words, first);

    while (va_arg(words, const char *) != NULL) {
        count++;
    }
    va_end(words);
    return count;
}

int main(void)
{
    printf("longest: %s\n", longest_word("tea", "cappuccino", "mocha", "latte", NULL));
    printf("longest of one: %s\n", longest_word("tea", NULL));
    print_all(", ", "latte", "mocha", "tea", NULL);
    print_all(" | ", "only", NULL);
    print_all("-", NULL);
    printf("count_args: %d and %d\n", count_args("a", "b", "c", NULL),
           count_args("a", NULL));
    return EXIT_SUCCESS;
}
