#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRODUCT_MAX 10
#define NAME_SIZE 20
#define LINE_SIZE 80

struct product {
    char name[NAME_SIZE];
    int quantity;
    double price;
};

/* Reads a line without the newline. Returns 0 at the end of input. */
static int read_line(char line[], const int size)
{
    if (fgets(line, size, stdin) == NULL) {
        return 0;
    }
    line[strcspn(line, "\n")] = '\0';
    return 1;
}

/* Parses "name quantity price". Returns 1 on success. */
static int parse_product(const char line[], struct product *const product)
{
    char name[NAME_SIZE];
    int quantity = 0;
    double price = 0.0;

    if (sscanf(line, "%19s %d %lf", name, &quantity, &price) != 3) {
        return 0;
    }
    snprintf(product->name, sizeof product->name, "%s", name);
    product->quantity = quantity;
    product->price = price;
    return 1;
}

static int compare_quantity(const void *const first, const void *const second)
{
    const struct product *const left = first;
    const struct product *const right = second;

    return (left->quantity > right->quantity) - (left->quantity < right->quantity);
}

int main(void)
{
    struct product products[PRODUCT_MAX];
    size_t count = 0;
    char line[LINE_SIZE];

    while (count < PRODUCT_MAX && read_line(line, sizeof line)) {
        if (parse_product(line, &products[count])) {
            count++;
        } else {
            fprintf(stderr, "skipped: %s\n", line);
        }
    }
    qsort(products, count, sizeof products[0], compare_quantity);
    for (size_t index = 0; index < count; index++) {
        printf("%-12s %4d  %7.2f\n", products[index].name,
               products[index].quantity, products[index].price);
    }
    return 0;
}
