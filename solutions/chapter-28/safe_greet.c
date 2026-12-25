#include <stdio.h>
#include <string.h>

#define NAME_SIZE 8

static void greet(const char name[])
{
    char buffer[NAME_SIZE];

    if (strlen(name) >= sizeof buffer) {
        printf("name too long\n");
        return;
    }
    strcpy(buffer, name);
    printf("Hello, %s\n", buffer);
}

int main(const int argc, const char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s name\n", argv[0]);
        return 1;
    }
    greet(argv[1]);
    return 0;
}
