#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define CENTS_PER_DOLLAR 100

/* A tiny printf for the cafe. Supported:
 *   %d  int      %s  string      %c  character
 *   %$  money: an int count of cents, shown as $12.50
 *   %%  a percent sign
 * Cents must not be negative. Returns the number of characters written,
 * or -1 for a bad format. */
static int cafe_vprintf(const char format[], va_list values)
{
    int written = 0;

    for (size_t i = 0; format[i] != '\0'; i++) {
        if (format[i] != '%') {
            putchar(format[i]);
            written++;
            continue;
        }

        i++;                                   /* look at the letter */
        switch (format[i]) {
        case 'd':
            written += printf("%d", va_arg(values, int));
            break;
        case 's':
            written += printf("%s", va_arg(values, const char *));
            break;
        case 'c':
            putchar(va_arg(values, int));      /* char arrives as int */
            written++;
            break;
        case '$': {
            const int cents = va_arg(values, int);
            assert(cents >= 0);
            written += printf("$%d.%02d", cents / CENTS_PER_DOLLAR,
                              cents % CENTS_PER_DOLLAR);
            break;
        }
        case '%':
            putchar('%');
            written++;
            break;
        default:
            /* Unknown letter, or the format ended after a '%'.
             * We cannot know the type, so we must not read a value. */
            putchar(format[i]);                /* the bad idea */
            written++;
            break;
        }
    }

    return written;
}

static int cafe_printf(const char format[], ...)
{
    va_list values;
    va_start(values, format);
    const int written = cafe_vprintf(format, values);
    va_end(values);
    return written;
}

int main(void)
{
    const int written = cafe_printf("Oops: %q then %d and %s\n", 5, 7, "end");
    printf("returned %d\n", written);
    return EXIT_SUCCESS;
}
