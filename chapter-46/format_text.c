#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Builds a string of exactly the right size, like asprintf.
 * The caller owns the result and must free() it. Returns NULL on failure. */
__attribute__((format(printf, 1, 2)))
static char *format_text(const char format[], ...)
{
    va_list values;
    va_start(values, format);

    va_list copy;
    va_copy(copy, values);                      /* keep a second reader */

    const int length = vsnprintf(NULL, 0, format, values);  /* measure */
    va_end(values);

    char *text = NULL;
    if (length >= 0) {
        text = malloc((size_t)length + 1);
        if (text != NULL) {
            vsnprintf(text, (size_t)length + 1, format, copy); /* fill */
        }
    }

    va_end(copy);
    return text;
}

int main(void)
{
    char *line = format_text("%d x %s = $%.2f", 3, "latte", 3 * 3.50);
    if (line == NULL) {
        return EXIT_FAILURE;
    }
    printf("%s  (%zu characters)\n", line, strlen(line));
    free(line);
    return EXIT_SUCCESS;
}
