#include <stdio.h>
#include <string.h>

#define SMALL_CUP_SIZE 6

int main(void)
{
    char small_cup[SMALL_CUP_SIZE];
    const char order[] = "Cappuccino";

    strcpy(small_cup, order);
    printf("small cup: %s\n", small_cup);
    return 0;
}
