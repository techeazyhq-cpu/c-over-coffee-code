#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/* The format string is argument 3, the values start at argument 4. */
__attribute__((format(printf, 3, 4)))
static void warn_at(const char file[], const int line, const char format[], ...)
{
    fprintf(stderr, "warning: %s:%d: ", file, line);

    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);

    fputc('\n', stderr);
}

/* The format is part of "...", so WARN("text") with no values works too. */
#define WARN(...) warn_at(__FILE__, __LINE__, __VA_ARGS__)

int main(void)
{
    const int cups = 3;

    WARN("milk is low");
    WARN("order: %d x %s", cups, "latte");
    /* WARN("order: %d", "latte");   <- gcc would warn about this line */
    return EXIT_SUCCESS;
}
