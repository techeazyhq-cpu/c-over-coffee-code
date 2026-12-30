#include <stdio.h>
#include <string.h>

#define DRINK_COUNT 5

static void sort_names(const size_t count, const char *names[const])
{
    for (size_t pass = 0; pass + 1 < count; pass++) {
        for (size_t i = 0; i + 1 < count - pass; i++) {
            if (strcmp(names[i], names[i + 1]) > 0) {
                const char *const spare = names[i];
                names[i] = names[i + 1];
                names[i + 1] = spare;
            }
        }
    }
}

static void print_names(const size_t count, const char *const names[const])
{
    for (size_t i = 0; i < count; i++) {
        printf("  %s\n", names[i]);
    }
}

int main(void)
{
    const char *drinks[DRINK_COUNT] = {
        "Mocha", "Latte", "Tea", "Americano", "Cappuccino"
    };

    printf("before:\n");
    print_names(DRINK_COUNT, drinks);

    sort_names(DRINK_COUNT, drinks);

    printf("after:\n");
    print_names(DRINK_COUNT, drinks);
    return 0;
}
