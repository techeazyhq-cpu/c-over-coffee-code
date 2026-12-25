#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define MAPS_PATH "/proc/self/maps"
#define LINE_SIZE 512
#define BYTES_PER_KIB 1024U

int main(void)
{
    FILE *const maps = fopen(MAPS_PATH, "r");

    if (maps == NULL) {
        perror(MAPS_PATH);
        return 1;
    }
    uintmax_t total = 0;
    uintmax_t heap = 0;
    uintmax_t stack = 0;
    uintmax_t executable = 0;
    char line[LINE_SIZE];

    while (fgets(line, sizeof line, maps) != NULL) {
        uintptr_t start = 0;
        uintptr_t end = 0;
        char permissions[5] = "";

        if (sscanf(line, "%" SCNxPTR "-%" SCNxPTR " %4s", &start, &end, permissions) != 3) {
            continue;
        }
        const uintmax_t size = end - start;

        total += size;
        if (strstr(line, "[heap]") != NULL) {
            heap += size;
        } else if (strstr(line, "[stack]") != NULL) {
            stack += size;
        }
        if (strchr(permissions, 'x') != NULL) {
            executable += size;
        }
    }
    fclose(maps);
    printf("total      %ju KiB\nheap       %ju KiB\nstack      %ju KiB\n"
           "executable %ju KiB\n", total / BYTES_PER_KIB, heap / BYTES_PER_KIB,
           stack / BYTES_PER_KIB, executable / BYTES_PER_KIB);
    return 0;
}
