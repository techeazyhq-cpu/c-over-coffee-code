#include <stdio.h>

#define BIG_BYTES (16 * 1024 * 1024)

static void use_big_array(void)
{
    char big[BIG_BYTES];

    big[0] = 'x';
    big[BIG_BYTES - 1] = 'y';
    printf("first %c, last %c\n", big[0], big[BIG_BYTES - 1]);
}

int main(void)
{
    use_big_array();
    return 0;
}
