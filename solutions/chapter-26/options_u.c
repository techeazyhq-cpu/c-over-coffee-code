#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int main(const int argc, char *const argv[])
{
    int shout = 0;
    int upper = 0;
    const char *customer = "guest";
    int next = 1;

    /* Options come first. A word that is not an option ends the loop. */
    while (next < argc && argv[next][0] == '-' && argv[next][1] != '\0') {
        const char *const option = argv[next];

        if (strcmp(option, "--") == 0) {
            next++;
            break;
        }
        if (strcmp(option, "-u") == 0) {
            upper = 1;
            next++;
        } else if (strcmp(option, "-s") == 0) {
            shout = 1;
            next++;
        } else if (strcmp(option, "-n") == 0 && next + 1 < argc) {
            customer = argv[next + 1];
            next += 2;
        } else {
            fprintf(stderr, "%s: unknown option \"%s\"\n", argv[0], option);
            return EXIT_FAILURE;
        }
    }

    if (next >= argc) {
        fprintf(stderr, "usage: %s [-s] [-u] [-n customer] [--] drink\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("%s: ", customer);
    for (const char *letter = argv[next]; *letter != '\0'; letter++) {
        putchar(upper ? toupper((unsigned char)*letter) : *letter);
    }
    printf("%s\n", shout ? "!" : "");
    return EXIT_SUCCESS;
}
