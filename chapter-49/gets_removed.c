#include <stdio.h>

int main(void)
{
    char name[16];

    gets(name);
    printf("Hello, %s\n", name);
    return 0;
}
