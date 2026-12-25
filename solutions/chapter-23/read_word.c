#include <stdio.h>
#include <string.h>

#define NAME_SIZE 16
/* The width in %15s is NAME_SIZE - 1: one byte stays free for the stop tile. */

int main(void)
{
    char name[NAME_SIZE];

    printf("Word? ");
    if (scanf("%15s", name) != 1) {
        printf("No word given.\n");
        return 1;
    }
    printf("\"%s\" has %zu letters\n", name, strlen(name));
    return 0;
}
