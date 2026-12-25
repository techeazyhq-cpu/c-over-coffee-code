#include <assert.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CENTS_PER_DOLLAR 100
#define NUMBER_TEXT_SIZE 40
#define BINARY_DIGITS 32U

/* A tiny printf for the cafe. Supported:
 *   %d  int       %s  string     %c  character
 *   %$  money: an int count of cents, shown as $12.50 (not negative)
 *   %b  a uint32_t in binary, without leading zeros (0 prints as 0)
 *   %t  a table number with a leading T and at least two digits: T07
 *   %%  a percent sign
 *
 * RETURN VALUE (our choice): the number of characters written, always,
 * even when the format is bad. At a bad conversion the function stops, so
 * the count is the characters before it. A caller that must know whether
 * the whole format was understood passes a bool to cafe_vformat. */

/* Where the characters go: one function and its destination. */
typedef struct {
    void (*put)(void *destination, char letter);
    void *destination;
} sink_t;

typedef struct {
    char *buffer;
    size_t size;            /* total size including the terminator */
    size_t used;            /* characters stored so far */
} buffer_target_t;

static void put_to_stdout(void *const destination, const char letter)
{
    (void)destination;
    putchar(letter);
}

static void put_to_buffer(void *const destination, const char letter)
{
    buffer_target_t *const target = destination;

    if (target->size > 0 && target->used + 1 < target->size) {
        target->buffer[target->used] = letter;
    }
    target->used++;                 /* counts even what did not fit */
}

static int put_text(const sink_t *const sink, const char text[])
{
    int count = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        sink->put(sink->destination, text[i]);
        count++;
    }
    return count;
}

static int put_binary(const sink_t *const sink, const uint32_t value)
{
    char digits[BINARY_DIGITS + 1];
    size_t length = 0;

    for (int bit = (int)BINARY_DIGITS - 1; bit >= 0; bit--) {
        const char digit = ((value >> bit) & 1U) != 0 ? '1' : '0';

        if (length > 0 || digit == '1' || bit == 0) {
            digits[length++] = digit;
        }
    }
    digits[length] = '\0';
    return put_text(sink, digits);
}

static int cafe_vformat(const sink_t *const sink, const char format[],
                        va_list values, bool *const ok)
{
    int written = 0;
    char text[NUMBER_TEXT_SIZE];

    *ok = true;
    for (size_t i = 0; format[i] != '\0'; i++) {
        if (format[i] != '%') {
            sink->put(sink->destination, format[i]);
            written++;
            continue;
        }
        i++;
        switch (format[i]) {
        case 'd':
            snprintf(text, sizeof text, "%d", va_arg(values, int));
            written += put_text(sink, text);
            break;
        case 's':
            written += put_text(sink, va_arg(values, const char *));
            break;
        case 'c':
            sink->put(sink->destination, (char)va_arg(values, int));
            written++;
            break;
        case '$': {
            const int cents = va_arg(values, int);

            assert(cents >= 0);
            snprintf(text, sizeof text, "$%d.%02d", cents / CENTS_PER_DOLLAR,
                     cents % CENTS_PER_DOLLAR);
            written += put_text(sink, text);
            break;
        }
        case 'b':
            written += put_binary(sink, va_arg(values, uint32_t));
            break;
        case 't':
            snprintf(text, sizeof text, "T%02d", va_arg(values, int));
            written += put_text(sink, text);
            break;
        case '%':
            sink->put(sink->destination, '%');
            written++;
            break;
        default:
            *ok = false;            /* unknown letter, or the format ended */
            return written;
        }
    }
    return written;
}

static int cafe_vprintf(const char format[], va_list values)
{
    const sink_t sink = { put_to_stdout, NULL };
    bool ok = true;

    return cafe_vformat(&sink, format, values, &ok);
}

static int cafe_printf(const char format[], ...)
{
    va_list values;
    va_start(values, format);
    const int written = cafe_vprintf(format, values);
    va_end(values);
    return written;
}

/* Like snprintf: the buffer is always terminated (when size > 0), and the
 * return value is the length the full text would have. */
static int cafe_snprintf(char buffer[], const size_t size, const char format[],
                         ...)
{
    buffer_target_t target = { buffer, size, 0 };
    const sink_t sink = { put_to_buffer, &target };
    bool ok = true;

    va_list values;
    va_start(values, format);
    const int written = cafe_vformat(&sink, format, values, &ok);
    va_end(values);
    if (size > 0) {
        buffer[target.used < size ? target.used : size - 1] = '\0';
    }
    return written;
}

int main(void)
{
    int n = cafe_printf("binary: %b %b %b %b\n", 5U, 255U, 0U, 0x80000000U);
    printf("(returned %d)\n", n);
    cafe_printf("tables: %t %t %t\n", 7, 12, 123);
    cafe_printf("%d x %s = %$\n", 3, "latte", 3 * 350);

    n = cafe_printf("Oops: %q then more\n", 5);
    printf("\nbad format: returned %d (the characters before %%q)\n", n);

    char small[12];
    n = cafe_snprintf(small, sizeof small, "Table %t: %$", 7, 1050);
    printf("snprintf: \"%s\", returned %d, size %zu\n", small, n, sizeof small);
    char big[64];
    n = cafe_snprintf(big, sizeof big, "Table %t: %$, flags %b", 7, 1050, 6U);
    printf("snprintf: \"%s\", returned %d\n", big, n);
    char text[8];
    assert(cafe_snprintf(text, sizeof text, "abc") == 3 && strcmp(text, "abc") == 0);
    assert(cafe_snprintf(text, 0, "abc") == 3);
    puts("checks passed");
    return EXIT_SUCCESS;
}
