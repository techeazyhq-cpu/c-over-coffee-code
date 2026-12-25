#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define SMALL_SIZE 16

/* Like snprintf, but the answer is simpler: the number of characters written
 * (without the terminator), or -1 when the text did not fit or the format
 * was bad. The buffer always holds a terminated string when size > 0. */
__attribute__((format(printf, 3, 4)))
static int string_printf(char buffer[], const size_t size,
                         const char format[], ...)
{
    if (size == 0) {
        return -1;
    }
    va_list values;
    va_start(values, format);
    const int needed = vsnprintf(buffer, size, format, values);
    va_end(values);

    if (needed < 0 || (size_t)needed >= size) {
        return -1;                          /* error or truncated */
    }
    return needed;
}

int main(void)
{
    char small[SMALL_SIZE];

    int written = string_printf(small, sizeof small, "%d x %s", 3, "tea");
    printf("fits:      %d, \"%s\"\n", written, small);

    written = string_printf(small, sizeof small, "%d x %s", 3, "cappuccino grande");
    printf("too long:  %d, \"%s\" (cut, still a string)\n", written, small);

    written = string_printf(small, SMALL_SIZE - 1 - 6, "%s", "123456789");
    printf("exact -1:  %d, \"%s\"\n", written, small);

    written = string_printf(small, 10, "%s", "123456789");
    printf("9 chars in 10 bytes: %d\n", written);
    written = string_printf(small, 9, "%s", "123456789");
    printf("9 chars in  9 bytes: %d\n", written);
    written = string_printf(small, 0, "%s", "x");
    printf("size 0:    %d\n", written);
    return EXIT_SUCCESS;
}
