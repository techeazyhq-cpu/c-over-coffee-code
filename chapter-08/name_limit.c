#include <stdio.h>

#define NAME_CAPACITY 8

int main(void)
{
    char name[NAME_CAPACITY] = "";

    printf("Name: ");
    const int items_read = scanf("%7s", name);

    if (items_read == 1) {
        printf("Hello, %s!\n", name);
    }
    return 0;
}
