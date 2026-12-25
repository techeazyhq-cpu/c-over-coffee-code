#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "bit_ops.h"

#define DAY_SHIFT 0U
#define DAY_WIDTH 5U
#define MONTH_SHIFT 5U
#define MONTH_WIDTH 4U
#define YEAR_SHIFT 9U
#define YEAR_WIDTH 7U
#define BASE_YEAR 2000U
#define MAX_DAY 31U
#define MAX_MONTH 12U
#define MAX_YEAR_OFFSET 127U

typedef uint16_t packed_date_t;

/* Returns false when a field does not fit. The Chapter 35 version cut
   the extra bits off silently. */
static bool pack_date(const unsigned int day, const unsigned int month,
                      const unsigned int year, packed_date_t *const date)
{
    if (day < 1 || day > MAX_DAY || month < 1 || month > MAX_MONTH
        || year < BASE_YEAR || year > BASE_YEAR + MAX_YEAR_OFFSET) {
        return false;
    }
    uint32_t packed = 0;

    packed = set_field(packed, DAY_SHIFT, DAY_WIDTH, day);
    packed = set_field(packed, MONTH_SHIFT, MONTH_WIDTH, month);
    packed = set_field(packed, YEAR_SHIFT, YEAR_WIDTH, year - BASE_YEAR);
    *date = (packed_date_t)packed;
    return true;
}

static void unpack_date(const packed_date_t date, unsigned int *const day,
                        unsigned int *const month, unsigned int *const year)
{
    *day = get_field(date, DAY_SHIFT, DAY_WIDTH);
    *month = get_field(date, MONTH_SHIFT, MONTH_WIDTH);
    *year = BASE_YEAR + get_field(date, YEAR_SHIFT, YEAR_WIDTH);
}

int main(void)
{
    packed_date_t date = 0;
    unsigned int day = 0;
    unsigned int month = 0;
    unsigned int year = 0;

    assert(pack_date(24, 12, 2026, &date));
    unpack_date(date, &day, &month, &year);
    printf("packed = 0x%04X, size = %zu bytes, back: %02u-%02u-%u\n", date,
           sizeof date, day, month, year);
    assert(day == 24 && month == 12 && year == 2026);

    assert(pack_date(31, 12, 2127, &date));         /* the last year */
    unpack_date(date, &day, &month, &year);
    assert(day == 31 && month == 12 && year == 2127);
    printf("last date: %02u-%02u-%u (0x%04X)\n", day, month, year, date);

    assert(!pack_date(32, 1, 2026, &date));         /* day too big */
    assert(!pack_date(1, 13, 2026, &date));         /* month too big */
    assert(!pack_date(1, 1, 2128, &date));          /* year too big */
    assert(!pack_date(1, 1, 1999, &date));          /* year too small */
    puts("bad dates are refused");
    return 0;
}
