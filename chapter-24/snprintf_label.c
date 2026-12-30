#include <stdio.h>

#define LABEL_SIZE 16

static void make_label(char *const label, const size_t capacity,
                       const char *const drink, const int cups)
{
    const int needed = snprintf(label, capacity, "%d x %s", cups, drink);

    printf("needed %2d letters, box holds %2zu, label is \"%s\"%s\n",
           needed, capacity - 1, label,
           (needed >= (int)capacity) ? "  <- cut short" : "");
}

int main(void)
{
    char label[LABEL_SIZE];

    make_label(label, sizeof label, "Latte", 2);
    make_label(label, sizeof label, "Cappuccino", 3);
    make_label(label, sizeof label, "Iced Caramel Macchiato", 12);
    return 0;
}
