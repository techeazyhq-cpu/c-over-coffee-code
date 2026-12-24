#include <stdio.h>

int total_calls = 0;          /* global */

void visit(void)
{
    int this_visit = 0;       /* local: made fresh on every call */

    this_visit = this_visit + 1;
    total_calls = total_calls + 1;
    printf("this_visit = %d, total_calls = %d\n", this_visit, total_calls);
}

int main(void)
{
    visit();
    visit();
    visit();
    return 0;
}
