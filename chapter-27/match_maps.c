#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAPS_PATH "/proc/self/maps"
#define LINE_SIZE 512
#define PERMISSIONS_SIZE 5
#define BIG_BLOCK_BYTES (1024 * 1024)

int cups_sold = 120;
int tables_free;

static void open_shop(void)
{
}

static void show_region(const char *const label, const void *const address)
{
    FILE *const maps = fopen(MAPS_PATH, "r");
    if (maps == NULL) {
        perror(MAPS_PATH);
        return;
    }

    const uintptr_t wanted = (uintptr_t)address;
    char line[LINE_SIZE];
    while (fgets(line, sizeof line, maps) != NULL) {
        uintptr_t start = 0;
        uintptr_t end = 0;
        char permissions[PERMISSIONS_SIZE] = "";
        int name_at = 0;
        if (sscanf(line, "%" SCNxPTR "-%" SCNxPTR " %4s %*s %*s %*s %n",
                   &start, &end, permissions, &name_at) < 3) {
            continue;
        }
        if (wanted >= start && wanted < end) {
            line[strcspn(line, "\n")] = '\0';
            const char *name = line + name_at;
            const char *const slash = strrchr(name, '/');
            if (slash != NULL) {
                name = slash + 1;
            }
            printf("%-20s %p\n", label, address);
            printf("  %" PRIxPTR "-%" PRIxPTR " %s %s\n", start, end,
                   permissions, name[0] == '\0' ? "(anonymous)" : name);
            break;
        }
    }
    fclose(maps);
}

int main(void)
{
    int cups_in_hand = 3;
    const char *const motto = "coffee first";
    char *const small_block = malloc(100);
    char *const big_block = malloc(BIG_BLOCK_BYTES);

    show_region("code", (const void *)open_shop);
    show_region("string literal", motto);
    show_region("initialized global", &cups_sold);
    show_region("uninitialized global", &tables_free);
    show_region("small malloc", small_block);
    show_region("big malloc", big_block);
    show_region("local variable", &cups_in_hand);

    free(small_block);
    free(big_block);
    return 0;
}
