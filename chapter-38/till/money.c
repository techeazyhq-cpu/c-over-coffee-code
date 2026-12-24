#include "money.h"

#include <stdio.h>

#define CENTS_PER_UNIT 100

void money_format(char text[], const size_t size, const int cents)
{
    snprintf(text, size, "%d.%02d", cents / CENTS_PER_UNIT,
             cents % CENTS_PER_UNIT);
}
