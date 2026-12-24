#include <stdio.h>

#define NAME_SIZE 16

int main(void)
{
    char name[NAME_SIZE];

    gets(name);
    printf("Hello, %s\n", name);
    return 0;
}
