#include <stdio.h>
#include <string.h>

#define NAME_SIZE 64

static void read_name(char name[], const size_t size)
{
    if (fgets(name, (int)size, stdin) == NULL) {
        name[0] = '\0';
        return;
    }
    name[strcspn(name, "\n")] = '\0';
}

int main(void)
{
    char name[NAME_SIZE];

    printf("Name for the order? ");
    read_name(name, sizeof name);

    printf("Hello, %s!\n", name);    /* the text is a value, not a format */
    return 0;
}
