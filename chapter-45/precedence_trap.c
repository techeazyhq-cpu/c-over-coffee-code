#include <stdio.h>

#define MILK_FLAG 0x04U

int main(void)
{
    const unsigned int extras = 0x02U;

    if (extras & MILK_FLAG == 0) {
        puts("no milk (according to the broken test)");
    } else {
        puts("milk (according to the broken test)");
    }
    if ((extras & MILK_FLAG) == 0) {
        puts("no milk (according to the right test)");
    } else {
        puts("milk (according to the right test)");
    }
    return 0;
}
