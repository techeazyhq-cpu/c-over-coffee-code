#include <stdint.h>
#include <stdio.h>

struct packed_date {
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year_since_2000 : 7;
};

/* The same bits, seen as one whole number. */
union date_view {
    struct packed_date fields;
    uint32_t raw;
};

int main(void)
{
    union date_view view = {.raw = 0};

    view.fields.day = 21;
    view.fields.month = 12;
    view.fields.year_since_2000 = 26;

    printf("raw = 0x%04X = %u\n", view.raw, view.raw);
    printf("day bits   (0 to 4)  : %u\n", view.raw & 0x1FU);
    printf("month bits (5 to 8)  : %u\n", (view.raw >> 5) & 0xFU);
    printf("year bits  (9 to 15) : %u\n", (view.raw >> 9) & 0x7FU);
    return 0;
}
