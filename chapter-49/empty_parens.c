#include <stdio.h>

static int cups_today();

int main(void)
{
    printf("%d\n", cups_today(5));
    return 0;
}

static int cups_today()
{
    return 42;
}
