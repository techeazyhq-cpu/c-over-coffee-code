#include <stdio.h>
#include <stdlib.h>

static void say_goodbye(void)
{
    puts("closing: goodbye");
}

static void count_the_till(void)
{
    puts("closing: counting the till");
}

int main(void)
{
    const char *const home = getenv("HOME");
    const char *const missing = getenv("NO_SUCH_VARIABLE_42");

    printf("HOME is %s\n", home != NULL ? home : "(not set)");
    printf("NO_SUCH_VARIABLE_42 is %s\n",
           missing != NULL ? missing : "(not set)");

    atexit(say_goodbye);
    atexit(count_the_till);
    puts("main is finishing");
    return EXIT_SUCCESS;
}
