/* till_main.c: a different file that only USES the jar */
#include <stdio.h>

extern int till_total;                /* declaration: "it exists elsewhere" */
void add_sale(const int amount);      /* declaration of a function */

int main(void)
{
    add_sale(120);
    add_sale(80);
    printf("till_total = %d\n", till_total);
    return 0;
}
