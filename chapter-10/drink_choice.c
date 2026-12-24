#include <stdio.h>

#define HOT_LIMIT_CELSIUS 25

static void suggest_drink(const int celsius)
{
    if (celsius >= HOT_LIMIT_CELSIUS) {
        printf("%d degrees: iced coffee today\n", celsius);
    } else {
        printf("%d degrees: a hot cappuccino today\n", celsius);
    }
}

int main(void)
{
    suggest_drink(31);
    suggest_drink(18);
    suggest_drink(25);
    return 0;
}
