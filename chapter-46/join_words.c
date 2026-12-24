#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define JOIN_SIZE 128

/* Joins words with a separator. The list ends with a NULL pointer. */
__attribute__((sentinel))
static void join_words(char result[], const size_t size,
                       const char separator[], ...)
{
    va_list words;
    va_start(words, separator);

    result[0] = '\0';
    const char *word = va_arg(words, const char *);
    while (word != NULL) {
        if (result[0] != '\0') {
            strncat(result, separator, size - strlen(result) - 1);
        }
        strncat(result, word, size - strlen(result) - 1);
        word = va_arg(words, const char *);
    }

    va_end(words);
}

int main(void)
{
    char line[JOIN_SIZE];

    join_words(line, sizeof line, ", ", "latte", "mocha", "tea", NULL);
    printf("%s\n", line);

    join_words(line, sizeof line, ", ", "latte", "mocha", "tea");
    printf("%s\n", line);
    return 0;
}
