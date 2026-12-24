#include <stdio.h>

#define SALE_COUNT 5
#define TABLE_COUNT 40

static const int sale_cents[SALE_COUNT] = {1500000000, 700000000, 450,
                                           300, 275};
static const int busy_tables[] = {3, 17, 33};

static int total_cents(void)
{
    int total = 0;

    for (int i = 0; i <= SALE_COUNT; i++) {
        total += sale_cents[i];
    }
    return total;
}

static unsigned long long busy_mask(void)
{
    unsigned long long mask = 0;

    for (int i = 0; i < 3; i++) {
        mask |= 1 << busy_tables[i];
    }
    return mask;
}

int main(void)
{
    printf("total: %d cents\n", total_cents());
    printf("busy tables (of %d): 0x%llx\n", TABLE_COUNT, busy_mask());
    return 0;
}
