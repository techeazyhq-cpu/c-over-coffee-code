#include "bill.h"

#include <limits.h>

#include "log.h"

#define PERCENT_TOTAL 100

static int total_cents = 0;
static int line_count = 0;
static int line_cents[BILL_MAX_LINES];

static bool would_overflow(const int price_cents)
{
    return price_cents > INT_MAX - total_cents;
}

bool bill_add(const int price_cents)
{
    if (line_count == BILL_MAX_LINES) {
        log_message("bill: the bill is full, line refused");
        return false;
    }
    if (would_overflow(price_cents)) {
        log_message("bill: total would overflow, line refused");
        return false;
    }
    line_cents[line_count] = price_cents;
    total_cents += price_cents;
    line_count++;
    log_message("bill: line added");
    return true;
}

/* total * percent could overflow an int, so split the total first:
   whole hundreds, and the rest (0 to 99). Both parts times percent
   (at most 100) are small enough. */
bool bill_discount_percent(const int percent)
{
    if (percent < 0 || percent > PERCENT_TOTAL) {
        log_message("bill: discount must be from 0 to 100 percent");
        return false;
    }

    const int hundreds = total_cents / PERCENT_TOTAL;
    const int rest = total_cents % PERCENT_TOTAL;
    const int discount =
        hundreds * percent + rest * percent / PERCENT_TOTAL;

    total_cents -= discount;
    log_message("bill: discount applied");
    return true;
}

int bill_total_cents(void)
{
    return total_cents;
}

int bill_line_count(void)
{
    return line_count;
}

int bill_line_cents(const size_t index)
{
    return (index < (size_t)line_count) ? line_cents[index] : 0;
}

void bill_reset(void)
{
    total_cents = 0;
    line_count = 0;
}
