#include <stdio.h>

#include "money.h"

int main(void)
{
    int cents = 0;
    const status_t status = parse_cents("2.50", &cents);

    if (status != STATUS_OK) {
        fprintf(stderr, "invalid price: %s\n", status_text(status));
        return 1;
    }
    printf("price: %d\n", cents);
    return 0;
}
