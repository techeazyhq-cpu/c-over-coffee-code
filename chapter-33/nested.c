#include <stdio.h>

#define NAME_SIZE 18

struct date {
    int year;
    int month;
    int day;
};

struct student {
    char name[NAME_SIZE];
    struct date birthday;      /* a box inside a box */
    double marks;
};

int main(void)
{
    const struct student asha = {
        .name = "Asha",
        .birthday = {.year = 2008, .month = 3, .day = 14},
        .marks = 78.5,
    };

    printf("%s was born on %04d-%02d-%02d\n", asha.name,
           asha.birthday.year, asha.birthday.month, asha.birthday.day);
    printf("sizeof(struct date)    = %zu\n", sizeof(struct date));
    printf("sizeof(struct student) = %zu\n", sizeof(struct student));
    return 0;
}
