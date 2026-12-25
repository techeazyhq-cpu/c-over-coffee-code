#include <stdio.h>
#include <stdlib.h>

#include "copy_verified.h"

int main(const int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s FROM TO\n", argv[0]);
        return EXIT_FAILURE;
    }

    const status_t status = copy_file_verified(argv[1], argv[2]);

    if (status != STATUS_OK) {
        fprintf(stderr, "%s: copy failed: %s\n", argv[0], status_text(status));
        return EXIT_FAILURE;
    }
    printf("copied %s to %s (same size)\n", argv[1], argv[2]);
    return EXIT_SUCCESS;
}
