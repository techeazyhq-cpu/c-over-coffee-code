#include <stdio.h>

int main(void)
{
    int cups = 3;
    int mugs = 2;
    int saucers = 4;
    int *cups_slip = &cups;
    int *mugs_slip = &mugs;
    int *saucers_slip = &saucers;

    printf("cups     lives at %p and holds %d\n", (void *)cups_slip, *cups_slip);
    printf("mugs     lives at %p and holds %d\n", (void *)mugs_slip, *mugs_slip);
    printf("saucers  lives at %p and holds %d\n", (void *)saucers_slip, *saucers_slip);
    return 0;
}
