#include <stdio.h>
#include <stdlib.h>

#define MAPS_PATH "/proc/self/maps"
#define LINE_SIZE 512

int main(void)
{
    FILE *const maps = fopen(MAPS_PATH, "r");
    if (maps == NULL) {
        perror(MAPS_PATH);
        return EXIT_FAILURE;
    }

    char line[LINE_SIZE];
    while (fgets(line, sizeof line, maps) != NULL) {
        fputs(line, stdout);
    }

    fclose(maps);
    return EXIT_SUCCESS;
}
