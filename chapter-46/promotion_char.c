#include <stdarg.h>
#include <stdio.h>

static int first_letter(const int count, ...)
{
    va_list letters;
    va_start(letters, count);
    const char letter = va_arg(letters, char);
    va_end(letters);
    return letter + count - count;
}

int main(void)
{
    printf("%c\n", first_letter(1, 'A'));
    return 0;
}
