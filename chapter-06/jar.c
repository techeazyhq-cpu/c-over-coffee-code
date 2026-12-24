#include <stdio.h>

int main(void)
{
    int cups;          /* declare: reserve a jar called cups */
    cups = 3;          /* assign: put 3 inside */
    printf("cups = %d\n", cups);

    cups = 5;          /* same jar, new content */
    printf("cups = %d\n", cups);

    int mugs = 2;      /* declare and fill in one step */
    printf("mugs = %d\n", mugs);
    return 0;
}
