#include <stdio.h>

#define LINE_SIZE 16

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "r");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    char line[LINE_SIZE];
    int line_count = 0;

    while (fgets(line, sizeof line, file) != NULL) {
        line_count++;
    }
    fclose(file);
    printf("%d lines (counted by fgets calls)\n", line_count);
    return 0;
}
