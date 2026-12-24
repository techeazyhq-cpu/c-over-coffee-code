#include <stdio.h>

#define BILL_IN_RUPEES 600

int main(void)
{
    int guests = 0;

    printf("Guests: ");
    if (scanf("%d", &guests) != 1) {
        return 1;
    }
    if (guests == 0) {
        printf("\nNobody is here to pay\n");
        return 1;
    }
    printf("\nEach pays %d rupees\n", BILL_IN_RUPEES / guests);
    return 0;
}
