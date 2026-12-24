#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("atoi(\"0\")     = %d\n", atoi("0"));
    printf("atoi(\"abc\")   = %d\n", atoi("abc"));
    printf("atoi(\"12abc\") = %d\n", atoi("12abc"));
    return 0;
}
