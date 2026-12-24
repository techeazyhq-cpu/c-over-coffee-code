#include <stdarg.h>
#include <stdio.h>

/* The mistake: reading the same va_list twice without va_copy. */
static void measure_then_print(const char format[], ...)
{
    va_list values;
    va_start(values, format);

    const int length = vsnprintf(NULL, 0, format, values);
    char text[64];
    vsnprintf(text, sizeof text, format, values);       /* second pass */
    printf("measured %d, text = \"%s\"\n", length, text);

    va_end(values);
}

int main(void)
{
    measure_then_print("%d x %s", 3, "latte");
    return 0;
}
