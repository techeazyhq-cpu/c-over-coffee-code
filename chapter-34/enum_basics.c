#include <stdio.h>

/* The tag is "light_state". The three names are its enumerators. */
enum light_state {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_YELLOW
};

int main(void)
{
    enum light_state now = LIGHT_GREEN;

    printf("LIGHT_RED    = %d\n", LIGHT_RED);
    printf("LIGHT_GREEN  = %d\n", LIGHT_GREEN);
    printf("LIGHT_YELLOW = %d\n", LIGHT_YELLOW);
    printf("now          = %d\n", now);
    printf("sizeof(now)          = %zu\n", sizeof now);
    printf("sizeof(LIGHT_GREEN)  = %zu\n", sizeof LIGHT_GREEN);

    now = LIGHT_YELLOW;
    if (now == LIGHT_YELLOW) {
        printf("slow down\n");
    }
    return 0;
}
