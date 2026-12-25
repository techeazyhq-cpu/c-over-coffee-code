#include <stdio.h>
#include <stdlib.h>

#define NAME_SIZE 4

struct greeter {
    char name[NAME_SIZE];
    void (*greet)(const char name[]);
};

static void greet_politely(const char name[])
{
    printf("Welcome, %s!\n", name);
}

int main(const int argc, const char *const argv[])
{
    struct greeter greeter = { "", greet_politely };

    if (argc != 2) {
        fprintf(stderr, "usage: %s name\n", argv[0]);
        return EXIT_FAILURE;
    }
    const int needed = snprintf(greeter.name, sizeof greeter.name, "%s",
                                argv[1]);
    if (needed < 0 || (size_t)needed >= sizeof greeter.name) {
        fprintf(stderr, "name is too long (the limit is %d characters)\n",
                NAME_SIZE - 1);
        return EXIT_FAILURE;
    }
    greeter.greet(greeter.name);
    return EXIT_SUCCESS;
}
