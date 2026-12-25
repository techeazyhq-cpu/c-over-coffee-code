#include <stdint.h>

void ring_bell_three_times(uint32_t *const bell)
{
    *bell = 1;
    *bell = 0;
    *bell = 1;
}

void ring_bell_three_times_v(volatile uint32_t *const bell)
{
    *bell = 1;
    *bell = 0;
    *bell = 1;
}
