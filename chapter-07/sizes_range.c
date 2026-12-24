#include <stdio.h>
#include <float.h>

int main(void)
{
    printf("float : %d digits, up to %e\n", FLT_DIG, FLT_MAX);
    printf("double: %d digits, up to %e\n", DBL_DIG, DBL_MAX);
    return 0;
}
