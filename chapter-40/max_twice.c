#include <stdio.h>

#define MAX(a, b) (((a) > (b)) ? (a) : (b))

static inline int max_int(const int a, const int b)
{
    return (a > b) ? a : b;
}

int main(void)
{
    int small = 5;
    int large = 3;
    printf("MAX(small++, large) = %d\n", MAX(small++, large));
    printf("small is now %d\n", small);

    small = 5;
    printf("max_int(small++, large) = %d\n", max_int(small++, large));
    printf("small is now %d\n", small);
    return 0;
}
