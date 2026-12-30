#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_PATH "cafe_log.csv"
#define NAME_SIZE 32
#define LINE_SIZE 128
#define ROW_FORMAT "%31[^,],%d,%d"   /* 31 = NAME_SIZE - 1 */
#define FIELDS_PER_ROW 3
#define BAD_NAME_LETTERS ",\n"
#define DECIMAL_BASE 10
#define MAX_NUMBER 100000
#define TEMP_PATH LOG_PATH ".tmp"
#define START_CAPACITY 4
#define SORT_OPTION "--sort-by-amount"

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

static long amount_of(const order_t *const order)
{
    return (long)order->cups * order->price_per_cup;
}

/* Biggest amount first; the same amount is ordered by name. */
static int compare_by_amount(const void *const left, const void *const right)
{
    const long left_amount = amount_of(left);
    const long right_amount = amount_of(right);

    if (left_amount != right_amount) {
        return (left_amount < right_amount) ? 1 : -1;
    }
    return strcmp(((const order_t *)left)->name,
                  ((const order_t *)right)->name);
}

/* Reads every good order into a dynamic array (Chapter 30). */
static order_t *load_orders(size_t *const count, int *const skipped_lines)
{
    FILE *const file = fopen(LOG_PATH, "r");

    if (file == NULL) {
        perror(LOG_PATH);
        return NULL;
    }

    size_t capacity = START_CAPACITY;
    order_t *orders = malloc(capacity * sizeof *orders);
    char line[LINE_SIZE];
    int line_number = 0;

    *count = 0;
    *skipped_lines = 0;
    while (orders != NULL && fgets(line, sizeof line, file) != NULL) {
        line_number++;

        const bool fits = strchr(line, '\n') != NULL || feof(file);
        order_t order;

        if (!fits) {
            skip_rest_of_line(file);
        }
        if (!fits || !parse_order(line, &order)) {
            fprintf(stderr, "line %d skipped: not an order\n", line_number);
            (*skipped_lines)++;
            continue;
        }
        if (*count == capacity) {
            order_t *const bigger = realloc(orders, capacity * 2 * sizeof *orders);

            if (bigger == NULL) {
                free(orders);
                orders = NULL;
                break;
            }
            orders = bigger;
            capacity *= 2;
        }
        orders[(*count)++] = order;
    }
    if (orders == NULL || ferror(file)) {
        fprintf(stderr, "could not read %s\n", LOG_PATH);
        free(orders);
        fclose(file);
        return NULL;
    }
    fclose(file);
    return orders;
}

static int report(const bool sort_by_amount)
{
    size_t count = 0;
    int skipped_lines = 0;
    order_t *const orders = load_orders(&count, &skipped_lines);

    if (orders == NULL) {
        return 1;
    }
    if (sort_by_amount) {
        qsort(orders, count, sizeof *orders, compare_by_amount);
    }

    long total = 0;

    printf("%-12s %5s %6s %7s\n", "name", "cups", "price", "amount");
    for (size_t index = 0; index < count; index++) {
        const long amount = amount_of(&orders[index]);

        printf("%-12s %5d %6d %7ld\n", orders[index].name, orders[index].cups,
               orders[index].price_per_cup, amount);
        total += amount;
    }
    printf("%-12s %5s %6s %7ld\n", "TOTAL", "", "", total);
    printf("bad lines skipped: %d\n", skipped_lines);
    free(orders);
    return 0;
}

/* Copies every line of the log except the orders of one name into a
   temporary file. Lines we do not understand are kept as they are. */
static bool copy_without_name(FILE *const old_file, FILE *const new_file,
                              const char name[], long *const removed)
{
    char piece[LINE_SIZE];
    const size_t name_length = strlen(name);
    bool at_line_start = true;
    bool dropping = false;

    while (fgets(piece, sizeof piece, old_file) != NULL) {
        if (at_line_start) {
            dropping = strncmp(piece, name, name_length) == 0
                       && piece[name_length] == ',';
            if (dropping) {
                (*removed)++;
            }
        }
        at_line_start = strchr(piece, '\n') != NULL;
        if (!dropping && fputs(piece, new_file) == EOF) {
            return false;
        }
    }
    return !ferror(old_file);
}

static int remove_orders(const char name[])
{
    FILE *const old_file = fopen(LOG_PATH, "r");

    if (old_file == NULL) {
        perror(LOG_PATH);
        return 1;
    }

    FILE *const new_file = fopen(TEMP_PATH, "w");

    if (new_file == NULL) {
        perror(TEMP_PATH);
        fclose(old_file);
        return 1;
    }

    long removed = 0;
    bool ok = copy_without_name(old_file, new_file, name, &removed);

    ok = ok && fflush(new_file) == 0 && fsync(fileno(new_file)) == 0;
    ok = (fclose(new_file) == 0) && ok;
    fclose(old_file);
    if (ok && removed > 0) {
        ok = rename(TEMP_PATH, LOG_PATH) == 0;
    }
    if (!ok || removed == 0) {
        remove(TEMP_PATH);
    }
    if (!ok) {
        perror("remove");
        return 1;
    }
    printf("removed %ld order(s) of %s\n", removed, name);
    return 0;
}

int main(const int argc, char *const argv[])
{
    if (argc == 5 && strcmp(argv[1], "add") == 0) {
        return add_order(argv[2], argv[3], argv[4]);
    }
    if (argc == 2 && strcmp(argv[1], "report") == 0) {
        return report(false);
    }
    if (argc == 3 && strcmp(argv[1], "report") == 0
        && strcmp(argv[2], SORT_OPTION) == 0) {
        return report(true);
    }
    if (argc == 3 && strcmp(argv[1], "remove") == 0) {
        return remove_orders(argv[2]);
    }
    fprintf(stderr, "usage: %s add NAME CUPS PRICE\n", argv[0]);
    fprintf(stderr, "       %s report [" SORT_OPTION "]\n", argv[0]);
    fprintf(stderr, "       %s remove NAME\n", argv[0]);
    return 2;
}
