#include <stdio.h>

#include "bit_ops.h"

enum light {
    LIGHT_SIGN,
    LIGHT_WINDOW,
    LIGHT_COUNTER,
    LIGHT_KITCHEN,
    LIGHT_PATIO,
    LIGHT_MENU_BOARD,
    LIGHT_BACK_ROOM,
    LIGHT_STORE_ROOM,
    LIGHT_TERRACE,
    LIGHT_COUNT
};

#define MORNING_LIGHTS                                                        \
    (bit_mask(LIGHT_SIGN) | bit_mask(LIGHT_WINDOW) | bit_mask(LIGHT_COUNTER) | \
     bit_mask(LIGHT_KITCHEN))
#define EVENING_LIGHTS                                                        \
    (bit_mask(LIGHT_PATIO) | bit_mask(LIGHT_MENU_BOARD) | bit_mask(LIGHT_SIGN))
#define BACK_LIGHTS (bit_mask(LIGHT_BACK_ROOM) | bit_mask(LIGHT_STORE_ROOM))

static void print_panel(const char title[], const uint32_t lights)
{
    printf("%-26s", title);
    for (int light = LIGHT_COUNT - 1; light >= 0; light--) {
        putchar(test_bit(lights, (unsigned int)light) ? '#' : '.');
    }
    printf("   0x%02X\n", (unsigned int)lights);
}

int main(void)
{
    uint32_t lights = 0;

    print_panel("shop is closed", lights);

    lights = set_bit(lights, LIGHT_SIGN);
    print_panel("set the sign", lights);

    lights |= MORNING_LIGHTS;
    print_panel("set all morning lights", lights);

    lights = toggle_bit(lights, LIGHT_PATIO);
    print_panel("toggle the patio", lights);

    lights = toggle_bit(lights, LIGHT_PATIO);
    print_panel("toggle the patio again", lights);

    lights = clear_bit(lights, LIGHT_KITCHEN);
    print_panel("clear the kitchen", lights);

    lights |= BACK_LIGHTS;
    print_panel("set the back lights", lights);

    lights &= ~BACK_LIGHTS;
    print_panel("clear the back lights", lights);

    lights ^= MORNING_LIGHTS;
    print_panel("toggle all morning", lights);

    lights = EVENING_LIGHTS | bit_mask(LIGHT_TERRACE);
    print_panel("evening lights + terrace", lights);

    puts("");
    const uint32_t wanted = bit_mask(LIGHT_SIGN) | bit_mask(LIGHT_WINDOW);
    lights = bit_mask(LIGHT_SIGN);
    printf("only the sign is on, wanted = sign and window\n");
    printf("  any wanted light on?   %s\n",
           (lights & wanted) != 0 ? "yes" : "no");
    printf("  all wanted lights on?  %s\n",
           (lights & wanted) == wanted ? "yes" : "no");
    return 0;
}
