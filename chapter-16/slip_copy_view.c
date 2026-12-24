#include <stdio.h>

void show_slip(int *slip)
{
    printf("  inside: slip holds        %p\n", (void *)slip);
    printf("  inside: slip itself is at %p\n", (void *)&slip);
    printf("  inside: *slip is          %d\n", *slip);
}

int main(void)
{
    int cups = 3;
    int *cups_slip = &cups;

    printf("main:   cups lives at     %p\n", (void *)&cups);
    printf("main:   cups_slip holds   %p\n", (void *)cups_slip);
    printf("main:   cups_slip is at   %p\n", (void *)&cups_slip);
    show_slip(cups_slip);
    return 0;
}
