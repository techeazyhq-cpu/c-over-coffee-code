#include <stdio.h>
#include <string.h>

#define LINE_SIZE 1024

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s word\n", argv[0]);
        return 2;
    }

    char line[LINE_SIZE];

    while (fgets(line, sizeof line, stdin) != NULL) {
        if (strstr(line, argv[1]) != NULL) {
            fputs(line, stdout);
        }
    }
    return 0;
}
