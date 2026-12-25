#include <stdio.h>

struct drink {
    int shots;
};

int read_shots(const struct drink *const order)
{
    if (order == NULL) {
        return -1;
    }
    return order->shots;
}

int main(void)
{
    const struct drink latte = {2};

    printf("shots: %d\n", read_shots(&latte));
    return 0;
}
