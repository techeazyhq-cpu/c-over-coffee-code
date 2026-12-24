#include <stdio.h>

static const int seat_count = 5;
static char seats[seat_count];

int main(void)
{
    printf("%zu\n", sizeof seats);
    return 0;
}
