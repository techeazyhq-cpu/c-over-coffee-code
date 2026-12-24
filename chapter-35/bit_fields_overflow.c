#include <stdio.h>

#define TOO_BIG_DAY 40U

struct packed_date {
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year_since_2000 : 7;
};

int main(void)
{
    struct packed_date date = {.day = 1, .month = 1, .year_since_2000 = 0};
    const unsigned int day_from_user = TOO_BIG_DAY;

    date.day = day_from_user;
    printf("stored %u in a 5-bit field, got back %u\n", day_from_user,
           date.day);

    date.day = 31;
    date.day = date.day + 1;
    printf("31 + 1 in a 5-bit field = %u\n", date.day);
    return 0;
}
