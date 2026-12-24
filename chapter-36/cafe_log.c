#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_PATH "cafe_log.csv"
#define NAME_SIZE 32
#define LINE_SIZE 128
#define ROW_FORMAT "%31[^,],%d,%d"   /* 31 = NAME_SIZE - 1 */
#define FIELDS_PER_ROW 3
#define BAD_NAME_LETTERS ",\n"
#define DECIMAL_BASE 10
#define MAX_NUMBER 100000

typedef struct {
    char name[NAME_SIZE];
    int cups;
    int price_per_cup;
} order_t;

static bool parse_whole_number(const char text[], int *const number)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    const bool is_clean = end != text && *end == '\0' && errno == 0;

    if (!is_clean || value < 0 || value > MAX_NUMBER) {
        return false;
    }
    *number = (int)value;
    return true;
}

static bool parse_order(const char line[], order_t *const order)
{
    return sscanf(line, ROW_FORMAT, order->name, &order->cups,
                  &order->price_per_cup) == FIELDS_PER_ROW;
}

/* Reads and throws away the rest of a line that did not fit the buffer. */
static void skip_rest_of_line(FILE *const file)
{
    int letter = fgetc(file);

    while (letter != '\n' && letter != EOF) {
        letter = fgetc(file);
    }
}

static int add_order(const char name[], const char cups_text[],
                     const char price_text[])
{
    order_t order = {.name = ""};

    if (strlen(name) >= NAME_SIZE || strpbrk(name, BAD_NAME_LETTERS) != NULL) {
        fprintf(stderr, "bad name: use at most %d letters and no commas\n",
                NAME_SIZE - 1);
        return 2;
    }
    if (!parse_whole_number(cups_text, &order.cups)
        || !parse_whole_number(price_text, &order.price_per_cup)) {
        fprintf(stderr, "cups and price must be whole numbers\n");
        return 2;
    }

    FILE *const file = fopen(LOG_PATH, "a");

    if (file == NULL) {
        perror(LOG_PATH);
        return 1;
    }
    fprintf(file, "%s,%d,%d\n", name, order.cups, order.price_per_cup);
    if (fclose(file) == EOF) {
        perror("saving " LOG_PATH);
        return 1;
    }
    printf("added: %d x %s\n", order.cups, name);
    return 0;
}

static int report(void)
{
    FILE *const file = fopen(LOG_PATH, "r");

    if (file == NULL) {
        perror(LOG_PATH);
        return 1;
    }

    char line[LINE_SIZE];
    int line_number = 0;
    int bad_lines = 0;
    long total = 0;

    printf("%-12s %5s %6s %7s\n", "name", "cups", "price", "amount");
    while (fgets(line, sizeof line, file) != NULL) {
        line_number++;

        const bool fits = strchr(line, '\n') != NULL || feof(file);
        order_t order;

        if (!fits) {
            skip_rest_of_line(file);
        }
        if (!fits || !parse_order(line, &order)) {
            fprintf(stderr, "line %d skipped: not an order\n", line_number);
            bad_lines++;
            continue;
        }

        const long amount = (long)order.cups * order.price_per_cup;

        printf("%-12s %5d %6d %7ld\n", order.name, order.cups,
               order.price_per_cup, amount);
        total += amount;
    }
    if (ferror(file)) {
        perror("reading " LOG_PATH);
        fclose(file);
        return 1;
    }
    fclose(file);
    printf("%-12s %5s %6s %7ld\n", "TOTAL", "", "", total);
    printf("bad lines skipped: %d\n", bad_lines);
    return 0;
}

int main(const int argc, char *const argv[])
{
    if (argc == 5 && strcmp(argv[1], "add") == 0) {
        return add_order(argv[2], argv[3], argv[4]);
    }
    if (argc == 2 && strcmp(argv[1], "report") == 0) {
        return report();
    }
    fprintf(stderr, "usage: %s add NAME CUPS PRICE\n", argv[0]);
    fprintf(stderr, "       %s report\n", argv[0]);
    return 2;
}
