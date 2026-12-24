#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    FILE *const file = fopen("/dev/full", "w");

    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    const int printed = fprintf(file, "latte 2\n");

    printf("fprintf returned %d (bytes accepted)\n", printed);
    if (fclose(file) == EOF) {
        printf("fclose failed: %s\n", strerror(errno));
        return 1;
    }
    printf("saved\n");
    return 0;
}
