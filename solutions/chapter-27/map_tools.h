#ifndef MAP_TOOLS_H
#define MAP_TOOLS_H

#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define MAPS_PATH "/proc/self/maps"
#define LINE_SIZE 512
#define PERMISSIONS_SIZE 5
#define NAME_SIZE 128

/* Finds the line of /proc/self/maps that holds the address. Returns 1 if
   found, and fills in the name, the permissions and the bounds. */
static inline int find_region(const void *const address, char *const name,
                              const size_t name_size, char *const permissions,
                              uintptr_t *const start, uintptr_t *const end)
{
    FILE *const maps = fopen(MAPS_PATH, "r");

    if (maps == NULL) {
        return 0;
    }
    const uintptr_t wanted = (uintptr_t)address;
    char line[LINE_SIZE];
    int found = 0;

    while (!found && fgets(line, sizeof line, maps) != NULL) {
        int name_at = 0;

        if (sscanf(line, "%" SCNxPTR "-%" SCNxPTR " %4s %*s %*s %*s %n", start,
                   end, permissions, &name_at) < 3) {
            continue;
        }
        if (wanted >= *start && wanted < *end) {
            line[strcspn(line, "\n")] = '\0';
            snprintf(name, name_size, "%s", line + name_at);
            if (name[0] == '\0') {
                snprintf(name, name_size, "%s", "(anonymous)");
            }
            found = 1;
        }
    }
    fclose(maps);
    return found;
}

#endif
