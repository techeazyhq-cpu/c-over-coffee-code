#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECIMAL_BASE 10
#define MENU_SIZE 4
#define MAX_CUPS 100

static const char *const menu_names[MENU_SIZE] = {
    "espresso", "latte", "mocha", "tea"
};
static const int menu_cents[MENU_SIZE] = {250, 350, 400, 200};

/* Finds a drink on the menu. Returns its position, or -1 if not there. */
static int find_drink(const char *const name)
{
    for (int i = 0; i < MENU_SIZE; i++) {
        if (strcmp(name, menu_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

/* Reads a cup count from 1 to MAX_CUPS. Returns 1 on success. */
static int parse_cups(const char *const text, int *const cups)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    if (end == text || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    if (value < 1 || value > MAX_CUPS) {
        return 0;
    }
    *cups = (int)value;
    return 1;
}

static void print_usage(const char *const program)
{
    fprintf(stderr, "usage: %s drink cups [drink cups ...]\n", program);
    fprintf(stderr, "drinks:");
    for (int i = 0; i < MENU_SIZE; i++) {
        fprintf(stderr, " %s", menu_names[i]);
    }
    fprintf(stderr, "\n");
}

int main(const int argc_in, char *const argv_in[])
{
    /* The -c option must be the first word. We skip it, so the pair check
       below counts only the drink and cups words. */
    const int total_only = argc_in > 1 && strcmp(argv_in[1], "-c") == 0;
    const int argc = total_only ? argc_in - 1 : argc_in;
    char *const *const argv = total_only ? argv_in + 1 : argv_in;

    /* We need at least one pair, and the words must come in pairs. */
    if (argc < 3 || (argc - 1) % 2 != 0) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    int total_cents = 0;

    for (int i = 1; i < argc; i += 2) {
        const int drink = find_drink(argv[i]);
        int cups = 0;

        if (drink < 0) {
            fprintf(stderr, "%s: we do not sell \"%s\"\n", argv[0], argv[i]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
        if (!parse_cups(argv[i + 1], &cups)) {
            fprintf(stderr, "%s: \"%s\" is not a cup count from 1 to %d\n",
                    argv[0], argv[i + 1], MAX_CUPS);
            return EXIT_FAILURE;
        }

        const int line_cents = cups * menu_cents[drink];

        if (!total_only) {
            printf("%3d x %-9s %4d.%02d\n", cups, menu_names[drink],
                   line_cents / 100, line_cents % 100);
        }
        total_cents += line_cents;
    }
    if (total_only) {
        printf("%d.%02d\n", total_cents / 100, total_cents % 100);
    } else {
        printf("%-15s %4d.%02d\n", "Total", total_cents / 100, total_cents % 100);
    }
    return EXIT_SUCCESS;
}
