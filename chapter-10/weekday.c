#include <stdio.h>

int main(void)
{
    int day = 0;

    printf("Day number (1 = Monday ... 7 = Sunday): ");
    if (scanf("%d", &day) != 1) {
        return 1;
    }

    switch (day) {
    case 1:
        printf("Monday: filter coffee\n");
        break;
    case 2:
        printf("Tuesday: masala tea\n");
        break;
    case 6:
        printf("Saturday: cappuccino\n");
        break;
    case 7:
        printf("Sunday: cold brew\n");
        break;
    default:
        printf("Day %d: ask the barista\n", day);
        break;
    }
    return 0;
}
