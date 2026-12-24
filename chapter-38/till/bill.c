#include "bill.h"

#include <limits.h>

#include "log.h"

static int total_cents = 0;
static int line_count = 0;

static bool would_overflow(const int price_cents)
{
    return price_cents > INT_MAX - total_cents;
}

bool bill_add(const int price_cents)
{
    if (would_overflow(price_cents)) {
        log_message("bill: total would overflow, line refused");
        return false;
    }
    total_cents += price_cents;
    line_count++;
    log_message("bill: line added");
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

void bill_reset(void)
{
    total_cents = 0;
    line_count = 0;
}
