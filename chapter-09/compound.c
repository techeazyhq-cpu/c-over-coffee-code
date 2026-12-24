#include <stdio.h>

int main(void)
{
    int tip_jar = 100;

    tip_jar += 50;
    printf("after += 50 : %d\n", tip_jar);
    tip_jar -= 30;
    printf("after -= 30 : %d\n", tip_jar);
    tip_jar *= 2;
    printf("after *= 2  : %d\n", tip_jar);
    tip_jar /= 7;
    printf("after /= 7  : %d\n", tip_jar);
    tip_jar %= 5;
    printf("after %%= 5  : %d\n", tip_jar);
    return 0;
}
