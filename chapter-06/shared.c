#include <stdio.h>

int cups_sold = 0;            /* global: defined outside every function */

void sell_cup(void)
{
    int price = 120;         /* local: lives only inside sell_cup */
    cups_sold = cups_sold + 1;
    printf("sell_cup: sold one cup for %d rupees\n", price);
}

void report(void)
{
    int price = 150;         /* a different jar, same name */
    printf("report:  %d cups sold so far (menu price %d)\n", cups_sold, price);
}

int main(void)
{
    sell_cup();
    sell_cup();
    sell_cup();
    report();
    return 0;
}
