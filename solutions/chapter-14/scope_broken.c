#include <stdio.h>

int main(void)
{
    for (int cup = 1; cup <= 3; cup++) {
        const int doubled = cup * 2;    /* lives only inside the loop body */
        printf("%d ", doubled);
    }
    printf("\nafter the loop: %d\n", doubled);   /* error: doubled is gone */
    return 0;
}
