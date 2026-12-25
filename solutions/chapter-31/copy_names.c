#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_COUNT 3

static void free_names(char **const copies, const size_t count)
{
    for (size_t index = 0; index < count; index++) {
        free(copies[index]);
    }
    free(copies);
}

/* An array of heap copies. Free it with free_names. NULL on failure. */
static char **copy_names(const char *const names[], const size_t count)
{
    char **const copies = calloc(count, sizeof *copies);

    if (copies == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < count; index++) {
        const size_t bytes = strlen(names[index]) + 1;

        copies[index] = malloc(bytes);
        if (copies[index] == NULL) {
            free_names(copies, count); /* free(NULL) is allowed */
            return NULL;
        }
        memcpy(copies[index], names[index], bytes);
    }
    return copies;
}

int main(void)
{
    const char *const names[NAME_COUNT] = {"Asha", "Ben", "Chitra"};
    char **const copies = copy_names(names, NAME_COUNT);

    if (copies == NULL) {
        return 1;
    }
    for (size_t index = 0; index < NAME_COUNT; index++) {
        printf("%s\n", copies[index]);
    }
    free_names(copies, NAME_COUNT);
    return 0;
}
