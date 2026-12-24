#include <stdio.h>

int main(const int argc, char *const argv[])
{
    printf("argc = %d\n", argc);
    printf("The first argument is: %c\n", argv[1][0]);
    return 0;
}
