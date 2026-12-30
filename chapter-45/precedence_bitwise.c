#include <stdio.h>

#define MILK_FLAG 0x04U

int main(void)
{
    const unsigned int extras = 0x02U;

    if (extras & MILK_FLAG == 0) {
        puts("no milk (according to the unbracketed test)");
    } else {
        puts("milk (according to the unbracketed test)");
    }
    if ((extras & MILK_FLAG) == 0) {
        puts("no milk (according to the bracketed test)");
    } else {
        puts("milk (according to the bracketed test)");
    }
    return 0;
}
