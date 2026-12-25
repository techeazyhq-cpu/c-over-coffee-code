#include <stdio.h>

int main(void)
{
    int i = 1;

    i++;                    /* i is 2 */
    const int sum = i + i;  /* both sides are 2 */
    i = sum;                /* we choose 4 */
    printf("i = %d\n", i);
    return 0;
}
