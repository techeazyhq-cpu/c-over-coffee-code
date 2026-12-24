#include <stdio.h>

/* Three whole ints: 12 bytes for a date. */
struct plain_date {
    unsigned int day;
    unsigned int month;
    unsigned int year_since_2000;
};

/* The same date in 5 + 4 + 7 = 16 bits. */
struct packed_date {
    unsigned int day : 5;             /* 0 to 31 */
    unsigned int month : 4;           /* 0 to 15 */
    unsigned int year_since_2000 : 7; /* 0 to 127 */
};

static void print_date(const struct packed_date date)
{
    printf("%02u-%02u-%u\n", date.day, date.month,
           2000U + date.year_since_2000);
}

int main(void)
{
    const struct packed_date today = {
        .day = 21, .month = 12, .year_since_2000 = 26};

    print_date(today);
    printf("sizeof(struct plain_date)  = %zu bytes\n",
           sizeof(struct plain_date));
    printf("sizeof(struct packed_date) = %zu bytes\n",
           sizeof(struct packed_date));
    return 0;
}
