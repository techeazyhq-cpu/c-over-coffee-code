#include <stdio.h>
#include <stdlib.h>

static void first_registered(void)
{
    puts("exit callback 1 (registered first)");
}

static void second_registered(void)
{
    puts("exit callback 2 (registered second)");
}

int main(void)
{
    atexit(first_registered);
    atexit(second_registered);
    puts("leaving main");
    return EXIT_SUCCESS;
}
