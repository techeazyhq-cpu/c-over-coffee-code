#include <stdio.h>

static int larger_of(const int first, const int second)
{
    return (first > second) ? first : second;
}

int main(void)
{
    const int cups = 4;

    printf("larger_of(3, 9) = %d\n", larger_of(3, 9));
    printf("We served %d cup%s\n", cups, (cups == 1) ? "" : "s");
    return 0;
}
