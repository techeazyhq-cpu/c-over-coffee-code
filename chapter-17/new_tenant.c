#include <stdio.h>

int *saved_slip = NULL;
int mugs_served = 0;

void remember_cups(void)
{
    int cups = 3;

    saved_slip = &cups;
}

void new_tenant(void)
{
    const int mugs = 99;
    const int saucers = 99;
    const int spoons = 99;

    mugs_served = mugs + saucers + spoons;
}

int main(void)
{
    remember_cups();
    printf("before the new tenant: *saved_slip = %d\n", *saved_slip);
    new_tenant();
    printf("after the new tenant:  *saved_slip = %d\n", *saved_slip);
    return 0;
}
