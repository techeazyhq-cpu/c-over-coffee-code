#include "counter.h"

static int count = 0;      /* private: no other file can name it */

int counter_next(void)
{
    count++;
    return count;
}

void counter_reset(void)
{
    count = 0;
}
