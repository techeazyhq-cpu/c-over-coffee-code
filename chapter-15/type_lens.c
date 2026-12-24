#include <stdio.h>

int main(void)
{
    int value = 258;
    int *as_int = &value;
    unsigned char *as_byte = (unsigned char *)&value;

    printf("through an int slip:           %d\n", *as_int);
    printf("through an unsigned char slip: %d\n", *as_byte);
    return 0;
}
