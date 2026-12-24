#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define CUSTOMER_COUNT 1000000U

struct extras_as_bools {
    bool milk;
    bool sugar;
    bool soy;
    bool decaf;
    bool extra_hot;
    bool takeaway;
    bool loyalty_card;
    bool birthday;
};

int main(void)
{
    printf("sizeof(bool)                  = %zu byte\n", sizeof(bool));
    printf("eight yes/no answers as bools = %zu bytes\n",
           sizeof(struct extras_as_bools));
    printf("eight yes/no answers as bits  = %zu byte\n", sizeof(uint8_t));
    printf("for %u customers: %zu bytes against %zu bytes\n", CUSTOMER_COUNT,
           CUSTOMER_COUNT * sizeof(struct extras_as_bools),
           CUSTOMER_COUNT * sizeof(uint8_t));
    return 0;
}
