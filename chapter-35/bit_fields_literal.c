#include <stdio.h>

struct packed_date {
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year_since_2000 : 7;
};

int main(void)
{
    struct packed_date date = {.day = 40, .month = 1, .year_since_2000 = 0};

    printf("day = %u\n", date.day);
    return 0;
}
