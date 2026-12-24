#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 8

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
    strcpy(greeter.name, argv[1]);
    greeter.greet(greeter.name);
    return EXIT_SUCCESS;
}
