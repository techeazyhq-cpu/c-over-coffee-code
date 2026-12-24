#include <stdio.h>

/* Write the definition you want, then put "typedef" in front of it. */
typedef unsigned long long count_t;
typedef double rupees_t;

static rupees_t total_price(const count_t cups, const rupees_t price)
{
    return (rupees_t)cups * price;
}

int main(void)
{
    const count_t cups = 3;
    const unsigned long long same_thing = cups;  /* no conversion needed */
    const rupees_t bill = total_price(same_thing, 45.5);

    printf("cups = %llu, bill = %.2f\n", cups, bill);
    printf("sizeof(count_t) = %zu, sizeof(unsigned long long) = %zu\n",
           sizeof(count_t), sizeof(unsigned long long));
    return 0;
}
