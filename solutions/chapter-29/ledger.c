#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UNIT_MAX 10
#define LINE_SIZE 64

static char *units[UNIT_MAX];

static int read_number(const char prompt[], size_t *const result)
{
    char line[LINE_SIZE];

    printf("%s", prompt);
    if (fgets(line, sizeof line, stdin) == NULL) {
        return 0;
    }

    char *end = NULL;
    const unsigned long value = strtoul(line, &end, 10);

    if (end == line) {
        return 0;
    }
    *result = value;
    return 1;
}

static void rent_unit(void)
{
    size_t slot = 0;
    size_t bytes = 0;

    if (!read_number("slot (0-9): ", &slot) || slot >= UNIT_MAX) {
        printf("no such slot\n");
        return;
    }
    if (units[slot] != NULL) {
        printf("slot %zu is already rented\n", slot);
        return;
    }
    if (!read_number("size in bytes: ", &bytes) || bytes == 0) {
        printf("bad size\n");
        return;
    }
    units[slot] = malloc(bytes);
    if (units[slot] == NULL) {
        printf("no room\n");
        return;
    }
    snprintf(units[slot], bytes, "tenant %zu", slot);
    printf("slot %zu rented, %zu bytes\n", slot, bytes);
}

static void show_units(void)
{
    for (size_t slot = 0; slot < UNIT_MAX; slot++) {
        if (units[slot] != NULL) {
            printf("slot %zu: %s\n", slot, units[slot]);
        }
    }
}

static void free_unit(void)
{
    size_t slot = 0;

    if (!read_number("slot to free: ", &slot) || slot >= UNIT_MAX) {
        printf("no such slot\n");
        return;
    }
    if (units[slot] == NULL) {
        printf("slot %zu is not rented\n", slot);
        return;
    }
    free(units[slot]);
    units[slot] = NULL;
    printf("slot %zu freed\n", slot);
}

int main(void)
{
    size_t choice = 0;

    while (read_number("1 rent, 2 show, 3 free, 4 quit: ", &choice)
           && choice != 4) {
        if (choice == 1) {
            rent_unit();
        } else if (choice == 2) {
            show_units();
        } else if (choice == 3) {
            free_unit();
        }
    }
    for (size_t slot = 0; slot < UNIT_MAX; slot++) {
        free(units[slot]);
    }
    return 0;
}
