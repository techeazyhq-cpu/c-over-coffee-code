#include <stdio.h>

int main(void)
{
    printf("1. stdout: taking the order\n");
    fprintf(stderr, "2. stderr: the milk is almost finished\n");
    printf("3. stdout: serving the coffee\n");
    fprintf(stderr, "4. stderr: the till is closing\n");
    return 0;
}
