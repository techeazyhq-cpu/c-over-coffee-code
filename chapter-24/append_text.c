#include <stdio.h>
#include <string.h>

#define BILL_SIZE 40

/* Adds source to the end of destination.
   Returns 1 when everything fitted, 0 when the text was cut short. */
static int append_text(char *const destination,
                        const size_t capacity,
                        const char *const source)
{
    const size_t used = strlen(destination);

    if (used >= capacity) {
        return 0;
    }
    const int needed = snprintf(destination + used, capacity - used,
                                "%s", source);

    return needed >= 0 && (size_t)needed < capacity - used;
}

int main(void)
{
    char bill[BILL_SIZE] = "";
    const char *const items[] = {
        "Latte, ", "Mocha, ", "Iced Caramel Macchiato, ", "Tea"
    };
    const size_t item_count = sizeof items / sizeof items[0];

    for (size_t i = 0; i < item_count; i++) {
        const int fitted = append_text(bill, sizeof bill, items[i]);

        printf("after \"%s\": \"%s\"%s\n", items[i], bill,
               fitted ? "" : "  <- cut short");
    }
    return 0;
}
