#include <stdio.h>

enum light_state {
    LIGHT_RED,
    LIGHT_GREEN,
    LIGHT_YELLOW
};

enum cup_size {
    CUP_SMALL_ML = 150,
    CUP_LARGE_ML = 350
};

int main(void)
{
    enum light_state light = 42;              /* no such light */
    enum light_state other = CUP_LARGE_ML;  /* a cup is not a light */
    const int plain = LIGHT_YELLOW + 5;

    printf("light = %d\n", light);
    printf("other = %d\n", other);
    printf("plain = %d\n", plain);
    printf("RED == SMALL? %s\n", LIGHT_RED == CUP_SMALL_ML ? "yes" : "no");
    return 0;
}
