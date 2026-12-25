#include <stdio.h>

static void print_line(const char text[])
{
    printf("main_part:  %s\n", text);
}

void receipt_part(void);

int main(void)
{
    print_line("hello from main_part");
    receipt_part();
    return 0;
}
