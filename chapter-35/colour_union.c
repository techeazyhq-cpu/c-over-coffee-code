#include <stdint.h>
#include <stdio.h>

typedef union {
    uint32_t packed;
    struct {
        uint8_t blue;
        uint8_t green;
        uint8_t red;
        uint8_t alpha;
    } channel;
} colour_t;

static void print_colour(const colour_t colour)
{
    printf("packed = 0x%08X  red = %3u  green = %3u  blue = %3u  alpha = %3u\n",
           colour.packed, colour.channel.red, colour.channel.green,
           colour.channel.blue, colour.channel.alpha);
}

int main(void)
{
    colour_t latte = {.packed = 0xFFC8A064U};

    print_colour(latte);

    latte.channel.green = 0;
    print_colour(latte);

    printf("sizeof(colour_t) = %zu\n", sizeof(colour_t));
    return 0;
}
