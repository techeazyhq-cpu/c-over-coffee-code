#include <stdio.h>

int main(void)
{
    unsigned _BitInt(12) order_code = 4095;     /* exactly 12 bits */
    order_code += 1;                            /* wraps like any unsigned */

    printf("sizeof = %zu bytes, value after +1 = %d\n",
           sizeof order_code, (int)order_code);
    return 0;
}
