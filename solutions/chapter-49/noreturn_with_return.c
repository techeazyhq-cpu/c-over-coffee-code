#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdnoreturn.h>

static void die(const char message[])
{
    fprintf(stderr, "fatal: %s\n", message);
    exit(EXIT_FAILURE);
}

static int shots_for_size(const char size[])
{
    if (strcmp(size, "small") == 0) {
        return 1;
    }
    if (strcmp(size, "large") == 0) {
        return 2;
    }
    die("unknown size");
    return -1;
}

int main(void)
{
    printf("large needs %d shots\n", shots_for_size("large"));
    printf("huge needs %d shots\n", shots_for_size("huge"));
    return 0;
}
