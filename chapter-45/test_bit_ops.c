#include <assert.h>
#include <stdio.h>

#include "bit_ops.h"

int main(void)
{
    assert(!test_bit(0, 0));
    assert(set_bit(0, 0) == 1U);
    assert(set_bit(0, 31) == 0x80000000U);
    assert(set_bit(set_bit(0, 3), 3) == 8U);
    assert(clear_bit(0xFFU, 0) == 0xFEU);
    assert(clear_bit(0, 5) == 0);
    assert(toggle_bit(toggle_bit(0x1234U, 9), 9) == 0x1234U);
    assert(count_bits(0) == 0);
    assert(count_bits(0xFFFFFFFFU) == WORD_BITS);
    assert(count_bits(0x80000001U) == 2);
    assert(get_field(0x3587U, 6, 2) == 2U);
    assert(set_field(0xFFFFU, 4, 4, 0) == 0xFF0FU);
    assert(set_field(0, 4, 2, 7) == 0x30U);
    puts("all bit_ops tests passed");
    return 0;
}
