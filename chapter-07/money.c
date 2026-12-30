#include <stdio.h>

#define PAISE_PER_RUPEE 100

static float add_coins_as_float(const int coin_count)
{
    float rupees = 0.0f;
    for (int coin = 0; coin < coin_count; coin++) {
        rupees += 0.10f;
    }
    return rupees;
}

static long add_coins_as_paise(const int coin_count, const int coin_paise)
{
    long total_paise = 0;
    for (int coin = 0; coin < coin_count; coin++) {
        total_paise += coin_paise;
    }
    return total_paise;
}

int main(void)
{
    const int coin_count = 1000000;

    /* Float way: add 10-paise coins as decimals */
    const float float_total = add_coins_as_float(coin_count);
    printf("float total:   %.2f rupees (should be 100000.00)\n", float_total);

    /* Integer way: count whole paise in an integer */
    const long paise_total = add_coins_as_paise(coin_count, 10);
    printf("integer total: %ld.%02ld rupees\n",
           paise_total / PAISE_PER_RUPEE, paise_total % PAISE_PER_RUPEE);
    return 0;
}
