#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(const int argc, char *const argv[])
{
    int shout = 0;
    const char *customer = "guest";
    int letter = 0;

    while ((letter = getopt(argc, argv, "sn:")) != -1) {
        if (letter == 's') {
            shout = 1;
        } else if (letter == 'n') {
            customer = optarg;
        } else {
            fprintf(stderr, "usage: %s [-s] [-n customer] drink\n", argv[0]);
            return EXIT_FAILURE;
        }
    }
    if (optind >= argc) {
        fprintf(stderr, "usage: %s [-s] [-n customer] drink\n", argv[0]);
        return EXIT_FAILURE;
    }
    printf("%s: %s%s\n", customer, argv[optind], shout ? "!" : "");
    return EXIT_SUCCESS;
}
