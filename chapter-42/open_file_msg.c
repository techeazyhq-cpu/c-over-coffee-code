#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(const int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *const input = fopen(argv[1], "r");

    if (input == NULL) {
        const int saved_errno = errno;

        fprintf(stderr, "%s: cannot open '%s' for reading: %s (errno %d)\n",
                argv[0], argv[1], strerror(saved_errno), saved_errno);
        return EXIT_FAILURE;
    }

    printf("%s opened fine\n", argv[1]);
    fclose(input);
    return EXIT_SUCCESS;
}
