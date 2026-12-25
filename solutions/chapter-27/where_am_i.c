#include <stdio.h>
#include <stdlib.h>

#include "map_tools.h"

int global_cups = 3;

static void show(const char *const label, const void *const address)
{
    char name[NAME_SIZE];
    char permissions[PERMISSIONS_SIZE] = "";
    uintptr_t start = 0;
    uintptr_t end = 0;

    if (find_region(address, name, sizeof name, permissions, &start, &end)) {
        printf("%-12s %p  %s  %s\n", label, address, permissions, name);
    }
}

int main(const int argc, char *const argv[])
{
    int local_cups = 1;
    char *const block = malloc(100);

    (void)argc;
    show("main", (const void *)main);
    show("global", &global_cups);
    show("local", &local_cups);
    show("malloc", block);
    show("argv[0]", argv[0]);     /* the words live at the top of the stack */
    free(block);
    return 0;
}
