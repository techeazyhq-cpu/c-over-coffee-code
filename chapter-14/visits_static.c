#include <stdio.h>

void greet_customer(void)
{
    static int visit_count = 0;

    visit_count++;
    printf("This is visit number %d\n", visit_count);
}

int main(void)
{
    greet_customer();
    greet_customer();
    greet_customer();
    return 0;
}
