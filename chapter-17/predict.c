#include <stdio.h>

int main(void)
{
    int tea = 5;
    int *first_slip = &tea;
    int *second_slip = NULL;

    if (second_slip == NULL) {
        second_slip = first_slip;
    }
    *second_slip = *second_slip + 1;
    printf("%d\n", tea);

    {
        int coffee = 8;

        second_slip = &coffee;
    }
    second_slip = NULL;
    printf("%s\n", second_slip == NULL ? "blank" : "has an address");
    return 0;
}
