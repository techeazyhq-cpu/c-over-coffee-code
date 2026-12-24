#include <stdio.h>

/* The team adds a fourth state: the light is blinking. */
enum light_state {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_YELLOW,
    LIGHT_BLINKING
};

static void describe_light(const enum light_state light)
{
    switch (light) {
    case LIGHT_RED:
        printf("stop\n");
        break;
    case LIGHT_GREEN:
        printf("go\n");
        break;
    case LIGHT_YELLOW:
        printf("slow down\n");
        break;
    }
}

int main(void)
{
    describe_light(LIGHT_BLINKING);
    return 0;
}
