#include <stdint.h>
#include <stdio.h>

#include "bit_ops.h"

#define FOLD_16 16U
#define FOLD_8 8U
#define FOLD_4 4U
#define FOLD_2 2U
#define FOLD_1 1U

/* 1 when an odd number of bits are on, 0 when the number is even. */
static unsigned int parity(const uint32_t value)
{
    uint32_t folded = value;

    folded ^= folded >> FOLD_16;
    folded ^= folded >> FOLD_8;
    folded ^= folded >> FOLD_4;
    folded ^= folded >> FOLD_2;
    folded ^= folded >> FOLD_1;
    return folded & 1U;
}

int main(void)
{
    const uint32_t votes = 523;
    const unsigned int flipped_bits[] = {0, 3, 7, 12, 20, 31};

    puts("One flipped bit changes a number by a power of two:");
    for (size_t index = 0; index < sizeof flipped_bits / sizeof flipped_bits[0];
         index++) {
        const unsigned int bit_index = flipped_bits[index];
        const uint32_t damaged = toggle_bit(votes, bit_index);

        printf("  flip bit %2u: %u -> %u   (%+lld)\n", bit_index, votes,
               damaged, (long long)damaged - (long long)votes);
    }

    puts("\nA parity bit stored beside the number notices one flip:");
    const unsigned int stored_parity = parity(votes);
    const uint32_t one_flip = toggle_bit(votes, 12);
    const uint32_t two_flips = toggle_bit(one_flip, 5);

    printf("  stored parity = %u\n", stored_parity);
    printf("  after one flip:  parity now %u -> %s\n", parity(one_flip),
           parity(one_flip) == stored_parity ? "looks fine" : "ERROR found");
    printf("  after two flips: parity now %u -> %s\n", parity(two_flips),
           parity(two_flips) == stored_parity ? "looks fine" : "ERROR found");
    return 0;
}
