#include <stdio.h>

struct packed_date {
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year_since_2000 : 7;
};

int main(void)
{
    struct packed_date date = {.day = 21, .month = 12, .year_since_2000 = 26};
    unsigned int *const where = &date.day;

    printf("%u\n", *where);
    return 0;
}
