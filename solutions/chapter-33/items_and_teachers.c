#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ITEM_COUNT 6

struct item {
    const char *name;
    int cups;
    double price;
};

struct teacher {
    char *name;
    int room;
};

static double price_per_cup(const struct item *const item)
{
    return item->price / item->cups;
}

static void print_bill(const size_t count, const struct item items[const])
{
    double total = 0.0;

    for (size_t index = 0; index < count; index++) {
        printf("  %-12s %d x  %7.2f\n", items[index].name, items[index].cups,
               items[index].price);
        total += items[index].price;
    }
    printf("  %-12s        %7.2f\n", "total", total);
}

static void sort_by_price_per_cup(const size_t count, struct item items[const])
{
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;

        for (size_t j = i + 1; j < count; j++) {
            if (price_per_cup(&items[j]) > price_per_cup(&items[best])) {
                best = j;
            }
        }
        if (best != i) {
            const struct item held = items[i];

            items[i] = items[best];
            items[best] = held;
        }
    }
}

/* A deep copy: the new teacher owns its own letters. */
static struct teacher copy_teacher(const struct teacher *const source)
{
    struct teacher copy = {.name = NULL, .room = source->room};
    const size_t bytes = strlen(source->name) + 1;

    copy.name = malloc(bytes);
    if (copy.name != NULL) {
        memcpy(copy.name, source->name, bytes);
    }
    return copy;
}

static void destroy_teacher(struct teacher *const teacher)
{
    free(teacher->name);
    teacher->name = NULL;
}

int main(void)
{
    struct item items[ITEM_COUNT] = {
        {"latte", 2, 9.00}, {"espresso", 1, 3.50}, {"cappuccino", 3, 12.30},
        {"mocha", 2, 8.40}, {"tea", 4, 10.00}, {"cold coffee", 1, 4.20},
    };

    printf("Bill:\n");
    print_bill(ITEM_COUNT, items);
    sort_by_price_per_cup(ITEM_COUNT, items);
    printf("Sorted by price per cup, high to low:\n");
    for (size_t index = 0; index < ITEM_COUNT; index++) {
        printf("  %-12s %.2f per cup\n", items[index].name,
               price_per_cup(&items[index]));
    }

    struct teacher first = {.name = malloc(8), .room = 12};

    if (first.name == NULL) {
        return 1;
    }
    strcpy(first.name, "Mr Rao");

    struct teacher second = copy_teacher(&first);

    if (second.name == NULL) {
        destroy_teacher(&first);
        return 1;
    }
    second.name[0] = 'D';
    second.name[1] = 'r';
    printf("first: %s, second: %s\n", first.name, second.name);
    destroy_teacher(&first);
    destroy_teacher(&second);
    return 0;
}
