#include <stdbool.h>
#include <stdio.h>

int main(void)
{
    const int cups_left = 42;
    const double half_cup = 0.5;
    const bool has_stock = cups_left;      /* any non-zero value becomes 1 */
    const bool has_milk = half_cup;        /* 0.5 is not zero, so it is 1 */
    const unsigned char byte_flag = 512;   /* 512 does not fit: becomes 0 */
    const bool bool_flag = 512;            /* any non-zero value: becomes 1 */

    printf("has_stock=%d has_milk=%d sizeof(bool)=%zu\n",
           has_stock, has_milk, sizeof(bool));
    printf("byte_flag=%d bool_flag=%d\n", byte_flag, bool_flag);
    return 0;
}
