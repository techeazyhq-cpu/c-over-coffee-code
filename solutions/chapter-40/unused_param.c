#include <stdio.h>

#include "portable.h"

static void say_hello(const char *const name, const int times)
{
    UNUSED(times); /* kept so that the function matches the callback type */
    printf("hello, %s\n", name);
}

int main(void)
{
    say_hello("Narmadha", 3);
    return 0;
}
