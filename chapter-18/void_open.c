#include <stdio.h>

int main(void)
{
    int cups = 3;
    void *parcel = &cups;
    int *cups_slip = parcel;

    printf("The parcel is at %p\n", parcel);
    printf("Inside: %d\n", *cups_slip);
    return 0;
}
