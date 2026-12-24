/* The same cafe_printf, but we promise gcc it is a printf. */
#include <stdarg.h>
#include <stdio.h>

__attribute__((format(printf, 1, 2)))
static int cafe_printf(const char format[], ...);

static int cafe_printf(const char format[], ...)
{
    va_list values;
    va_start(values, format);
    const int written = vprintf(format, values);
    va_end(values);
    return written;
}

int main(void)
{
    cafe_printf("%d x %s = %$\n", 3, "latte", 1050);
    return 0;
}
