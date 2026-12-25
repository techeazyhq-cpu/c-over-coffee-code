#include <stdio.h>

static void write_through_the_slip(void)
{
    int mugs = 4;
    int *slip = &mugs;

    *slip = *slip * 2;                    /* only the slip is used */
    printf("mugs = %d\n", mugs);          /* 8 */
}

static void move_the_slip(void)
{
    int morning_cups = 0;
    int evening_cups = 0;
    int *slip = &morning_cups;

    *slip = 10;
    slip = &evening_cups;                 /* the slip now leads somewhere else */
    *slip = 20;
    printf("morning %d, evening %d\n", morning_cups, evening_cups);
}

static void two_slips_one_house(void)
{
    int cups = 3;
    int *first = &cups;
    int *second = &cups;

    *first = 9;
    printf("through second: %d\n", *second);
    printf("first == second: %d, *first == *second: %d\n",
           first == second, *first == *second);
}

static void same_value_different_houses(void)
{
    int left = 5;
    int right = 5;
    int *first = &left;
    int *second = &right;

    /* The slips are different (two houses), the contents are the same. */
    printf("first == second: %d, *first == *second: %d\n",
           first == second, *first == *second);
}

static void safe_print(int *slip)
{
    if (slip == NULL) {
        printf("no order\n");
    } else {
        printf("%d\n", *slip);
    }
}

static void aliasing(void)
{
    int cups = 0;
    int *slip = &cups;

    *slip = 5;
    cups = cups + 1;
    printf("cups = %d, *slip = %d\n", cups, *slip);   /* both 6 */
}

int main(void)
{
    write_through_the_slip();
    move_the_slip();
    two_slips_one_house();
    same_value_different_houses();
    safe_print(NULL);
    int order = 3;
    safe_print(&order);
    aliasing();

    int typed = 0;
    int *slip = &typed;
    printf("Type a number: ");
    if (scanf("%d", slip) == 1) {     /* the slip IS the address scanf wants */
        printf("typed = %d\n", typed);
    }
    return 0;
}
