#include <stdio.h>

int main(void)
{
    const char customer_name[] = "Narmadha";
    const int cups = 3;
    const double price_per_cup = 4.5;
    const char grade = 'A';

    printf("Name:  %s\n", customer_name);
    printf("Cups:  %d\n", cups);
    printf("Price: %f\n", price_per_cup);
    printf("Grade: %c\n", grade);
    printf("Done: 100%% of the form is filled\n");
    return 0;
}
