#include <stdio.h>

static void print_line(const char text[])
{
    printf("receipt_part: [%s]\n", text);
}

void receipt_part(void)
{
    print_line("hello from receipt_part");
}
