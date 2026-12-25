#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#define SALE_COUNT 5
#define TABLE_COUNT 40
#define BUSY_COUNT 4

static const int32_t sale_cents[SALE_COUNT] = {1500000000, 700000000, 450,
                                               300, 275};
static const int busy_tables[] = {3, 17, 33};

static_assert(sizeof busy_tables / sizeof busy_tables[0] == BUSY_COUNT,
              "BUSY_COUNT must match the number of busy tables");

static int64_t total_cents(void)
{
    int64_t total = 0;

    for (int i = 0; i < SALE_COUNT; i++) {
        total += sale_cents[i];
    }
    return total;
}

static uint64_t busy_mask(void)
{
    uint64_t mask = 0;

    for (int i = 0; i < BUSY_COUNT; i++) {
        mask |= UINT64_C(1) << busy_tables[i];
    }
    return mask;
}

int main(void)
{
    printf("total: %lld cents\n", (long long)total_cents());
    printf("busy tables (of %d): 0x%llx\n", TABLE_COUNT,
           (unsigned long long)busy_mask());
    return 0;
}
