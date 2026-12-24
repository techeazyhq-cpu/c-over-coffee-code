#include <stdio.h>

#define NAME_SIZE 8

int main(void)
{
    char name[NAME_SIZE];

    printf("Name for the cup? ");
    if (scanf("%7s", name) != 1) {
        printf("No name given.\n");
        return 1;
    }
    printf("Cup for: %s\n", name);
    return 0;
}
