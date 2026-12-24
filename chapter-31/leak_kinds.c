#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_COUNT 3
#define NAME_SIZE 16

static char *g_last_name; /* a global: still pointed to when the program ends */

static char *copy_name(const char name[])
{
    char *const copy = malloc(NAME_SIZE);

    if (copy == NULL) {
        return NULL;
    }
    snprintf(copy, NAME_SIZE, "%s", name);
    return copy;
}

int main(void)
{
    const char *const names[NAME_COUNT] = {"Asha", "Ben", "Chitra"};
    char **const copies = malloc(NAME_COUNT * sizeof *copies);

    if (copies == NULL) {
        return 1;
    }
    for (int index = 0; index < NAME_COUNT; index++) {
        copies[index] = copy_name(names[index]);
    }
    g_last_name = copy_name("Dev");

    printf("%s %s %s %s\n", copies[0], copies[1], copies[2], g_last_name);
    /* We forget to free the three names and the array that holds them. */
    return 0;
}
