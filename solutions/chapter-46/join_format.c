#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Returns a malloc'ed string of exactly the right size. The caller must
 * free() it. Returns NULL when the format is bad or memory is short. */
__attribute__((format(printf, 1, 2)))
static char *join_format(const char format[], ...)
{
    va_list values;
    va_start(values, format);

    va_list copy;
    va_copy(copy, values);                  /* one reader to measure, one to fill */
    const int length = vsnprintf(NULL, 0, format, values);
    va_end(values);

    char *text = NULL;
    if (length >= 0) {
        text = malloc((size_t)length + 1);
        if (text != NULL) {
            vsnprintf(text, (size_t)length + 1, format, copy);
        }
    }
    va_end(copy);
    return text;
}

int main(void)
{
    char *bill = join_format("%d x %s = $%.2f", 3, "latte", 3 * 3.50);
    char *empty = join_format("%s", "");
    char *long_text = join_format("%0*d", 3000, 7);

    if (bill == NULL || empty == NULL || long_text == NULL) {
        free(bill);
        free(empty);
        free(long_text);
        return EXIT_FAILURE;
    }
    printf("%s  (%zu characters)\n", bill, strlen(bill));
    printf("empty: length %zu\n", strlen(empty));
    printf("long: length %zu, last character %c\n", strlen(long_text),
           long_text[strlen(long_text) - 1]);
    free(bill);
    free(empty);
    free(long_text);
    return EXIT_SUCCESS;
}
