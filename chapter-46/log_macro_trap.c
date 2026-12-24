#include <stdarg.h>
#include <stdio.h>

static void log_at(const char file[], const int line, const char format[], ...)
{
    fprintf(stderr, "%s:%d: ", file, line);
    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);
    fputc('\n', stderr);
}

/* The trap: format is named, so "..." may be empty. */
#define LOG(format, ...) log_at(__FILE__, __LINE__, format, __VA_ARGS__)

int main(void)
{
    LOG("order: %d x %s", 3, "latte");
    LOG("shop opened");
    return 0;
}
