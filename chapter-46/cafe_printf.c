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
            return -1;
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
    cafe_printf("Welcome to %s!\n", "Over Coffee");
    cafe_printf("%d x %s = %$\n", 3, "latte", 3 * 350);
    cafe_printf("Tip: %$ (that is 10%% of %$)\n", 135, 1350);
    cafe_printf("Table %d, seat %c\n", 12, 'B');

    const int written = cafe_printf("Oops: %q\n", 5);
    printf("\nbad format returned %d\n", written);
    return EXIT_SUCCESS;
}
