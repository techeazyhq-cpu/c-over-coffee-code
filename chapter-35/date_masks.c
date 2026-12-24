#include <stdint.h>
#include <stdio.h>

#define DAY_BITS 5
#define MONTH_BITS 4
#define YEAR_BITS 7
#define DAY_SHIFT 0
#define MONTH_SHIFT (DAY_SHIFT + DAY_BITS)
#define YEAR_SHIFT (MONTH_SHIFT + MONTH_BITS)
#define DAY_MASK ((1U << DAY_BITS) - 1U)
#define MONTH_MASK ((1U << MONTH_BITS) - 1U)
#define YEAR_MASK ((1U << YEAR_BITS) - 1U)

typedef uint16_t packed_date_t;

static packed_date_t pack_date(const unsigned int day, const unsigned int month,
                               const unsigned int year_since_2000)
{
    return (packed_date_t)(((day & DAY_MASK) << DAY_SHIFT) |
                           ((month & MONTH_MASK) << MONTH_SHIFT) |
                           ((year_since_2000 & YEAR_MASK) << YEAR_SHIFT));
}

static unsigned int date_day(const packed_date_t date)
{
    return (date >> DAY_SHIFT) & DAY_MASK;
}

static unsigned int date_month(const packed_date_t date)
{
    return (date >> MONTH_SHIFT) & MONTH_MASK;
}

static unsigned int date_year(const packed_date_t date)
{
    return 2000U + ((date >> YEAR_SHIFT) & YEAR_MASK);
}

int main(void)
{
    const packed_date_t today = pack_date(21, 12, 26);

    printf("packed = 0x%04X, size = %zu bytes\n", today, sizeof today);
    printf("%02u-%02u-%u\n", date_day(today), date_month(today),
           date_year(today));
    return 0;
}
