#include <stdio.h>

#define DRINK_COUNT 4
#define DRINK_WIDTH 12

int main(void)
{
    char boxed[DRINK_COUNT][DRINK_WIDTH] = {
        "Latte", "Mocha", "Cappuccino", "Tea"
    };
    const char *const plaques[DRINK_COUNT] = {
        "Latte", "Mocha", "Cappuccino", "Tea"
    };

    printf("sizeof boxed   = %zu bytes (%d boxes of %d)\n",
           sizeof boxed, DRINK_COUNT, DRINK_WIDTH);
    printf("sizeof plaques = %zu bytes (%d slips)\n",
           sizeof plaques, DRINK_COUNT);

    boxed[0][0] = 'B';
    printf("boxed[0]   = %s\n", boxed[0]);
    printf("plaques[0] = %s\n", plaques[0]);
    printf("sizeof boxed[0]   = %zu\n", sizeof boxed[0]);
    printf("sizeof plaques[0] = %zu\n", sizeof plaques[0]);
    return 0;
}
