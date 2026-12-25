#include <stdio.h>

int main(void)
{
    int last_cup = 0;               /* defined before the loop: still alive after it */

    for (int cup = 1; cup <= 3; cup++) {
        last_cup = cup;
    }
    printf("last cup: %d\n", last_cup);
    return 0;
}
