#include <stdio.h>

int main(void)
{
    int cups = 3;
    void *parcel = &cups;

    printf("The parcel is at %p\n", parcel);
    printf("Inside: %d\n", *parcel);
    return 0;
}
