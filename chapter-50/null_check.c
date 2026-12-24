#include <stdio.h>

struct drink {
    int shots;
};

int read_shots(const struct drink *const order)
{
    const int shots = order->shots;

    if (order == NULL) {
        return -1;
    }
    return shots;
}

int main(void)
{
    const struct drink latte = {2};

    printf("shots: %d\n", read_shots(&latte));
    return 0;
}
