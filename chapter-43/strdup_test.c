#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char *const copy = strdup("espresso");

    if (copy == NULL) {
        return EXIT_FAILURE;
    }
    puts(copy);
    free(copy);
    return EXIT_SUCCESS;
}
