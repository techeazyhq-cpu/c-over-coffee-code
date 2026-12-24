#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Makes a private copy of text. The caller owns it and must free it. */
static char *create_copy(const char text[])
{
    const size_t bytes = strlen(text) + 1;
    char *const copy = malloc(bytes);

    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, bytes);
    return copy;
}

int main(void)
{
    char name[] = "Narmadha";
    char *const copy = create_copy(name);

    if (copy == NULL) {
        return 1;
    }
    strcpy(name, "Vasanth");

    printf("name: %s\n", name);
    printf("copy: %s\n", copy);

    free(copy);
    return 0;
}
