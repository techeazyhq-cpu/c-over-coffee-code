#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#define RED_SHIFT 16U
#define GREEN_SHIFT 8U
#define BYTE_MASK 0xFFU
#define FULL_LEVEL 0xFFU

static uint32_t pack_rgb(const uint8_t red, const uint8_t green,
                         const uint8_t blue)
{
    return ((uint32_t)red << RED_SHIFT) | ((uint32_t)green << GREEN_SHIFT)
           | blue;
}

static uint8_t rgb_red(const uint32_t colour)
{
    return (uint8_t)((colour >> RED_SHIFT) & BYTE_MASK);
}

static uint8_t rgb_green(const uint32_t colour)
{
    return (uint8_t)((colour >> GREEN_SHIFT) & BYTE_MASK);
}

static uint8_t rgb_blue(const uint32_t colour)
{
    return (uint8_t)(colour & BYTE_MASK);
}

static const char *level_word(const uint8_t level)
{
    if (level == 0) {
        return "none";
    }
    return level == FULL_LEVEL ? "full" : "part";
}

int main(void)
{
    const uint32_t orange = 0xFF8000U;

    printf("0x%06X: red %u (%s), green %u (%s), blue %u (%s)\n", orange,
           rgb_red(orange), level_word(rgb_red(orange)), rgb_green(orange),
           level_word(rgb_green(orange)), rgb_blue(orange),
           level_word(rgb_blue(orange)));
    printf("full red, about half green, no blue: orange.\n");
    assert(pack_rgb(0xFF, 0x80, 0x00) == orange);
    assert(pack_rgb(rgb_red(orange), rgb_green(orange), rgb_blue(orange))
           == orange);
    assert(pack_rgb(0, 0, 0) == 0);
    assert(pack_rgb(0xFF, 0xFF, 0xFF) == 0xFFFFFFU);
    return 0;
}
