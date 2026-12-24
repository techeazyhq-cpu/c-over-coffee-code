#include <stdio.h>

#define SHOW_INT(expression) printf(#expression " = %d\n", (expression))

#define DEFINE_MAX_FUNCTION(type)                       \
    static type max_##type(const type a, const type b) \
    {                                                   \
        return (a > b) ? a : b;                         \
    }

DEFINE_MAX_FUNCTION(int)
DEFINE_MAX_FUNCTION(double)

int main(void)
{
    const int cups = 4;
    const int price = 3;

    SHOW_INT(cups * price + 1);
    SHOW_INT(cups > price);
    printf("max_int(7, 9)       = %d\n", max_int(7, 9));
    printf("max_double(2.5, 1.5) = %.1f\n", max_double(2.5, 1.5));
    return 0;
}
