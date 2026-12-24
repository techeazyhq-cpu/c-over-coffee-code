#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SMALL_BYTES 100
#define BIG_BYTES (1024 * 1024)
#define LINE_SIZE 256

static void show_map_line_for(const char label[], const uintptr_t address)
{
    FILE *const maps = fopen("/proc/self/maps", "r");
    char line[LINE_SIZE];

    if (maps == NULL) {
        return;
    }
    while (fgets(line, sizeof line, maps) != NULL) {
        unsigned long low = 0;
        unsigned long high = 0;

        if (sscanf(line, "%lx-%lx", &low, &high) == 2
            && address >= low && address < high) {
            line[strcspn(line, "\n")] = '\0';
            printf("%-6s %p lies in: %s\n", label, (void *)address, line);
            break;
        }
    }
    fclose(maps);
}

int main(void)
{
    void *const small = malloc(SMALL_BYTES);
    void *const big = malloc(BIG_BYTES);

    if (small == NULL || big == NULL) {
        free(small);
        free(big);
        return 1;
    }

    show_map_line_for("small", (uintptr_t)small);
    show_map_line_for("big", (uintptr_t)big);

    free(small);
    free(big);
    return 0;
}
