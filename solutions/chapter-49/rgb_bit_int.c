/* Exercise 36: _BitInt(24) for an RGB colour. Needs Clang 18 or newer.
   Build: clang -std=c23 -Wall -Wextra -Wpedantic */
#include <stdio.h>

typedef unsigned _BitInt(24) rgb_t;

enum { RED_SHIFT = 16, GREEN_SHIFT = 8, RGB_BITS = 24 };   /* Clang 18 has no constexpr */

static rgb_t make_rgb(const unsigned red, const unsigned green,
                      const unsigned blue)
{
    return (rgb_t)((red << RED_SHIFT) | (green << GREEN_SHIFT) | blue);
}

int main(void)
{
    const rgb_t brown = make_rgb(0x80, 0x40, 0x20);
    const rgb_t white = 0xFFFFFF;
    const rgb_t one_more = (rgb_t)(white + 1);  /* wraps inside 24 bits */
    const rgb_t darker = (rgb_t)(brown - 0x900000); /* wraps below zero */

    printf("sizeof(rgb_t) = %zu bytes, but only %d bits count\n",
           sizeof(rgb_t), RGB_BITS);
    printf("brown        = %06x\n", (unsigned)brown);
    printf("white + 1    = %06x\n", (unsigned)one_more);
    printf("brown - 0x900000 = %06x\n", (unsigned)darker);
    return 0;
}
