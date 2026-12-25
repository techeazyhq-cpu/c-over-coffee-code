#include <stddef.h>
#include <stdio.h>

#define DAYS_PER_MONTH 30 /* simple model: every month has 30 days */
#define MONTHS_PER_YEAR 12
#define DAYS_PER_YEAR (DAYS_PER_MONTH * MONTHS_PER_YEAR)
#define DATE_COUNT 3

struct student_loose {
    char grade;
    int roll_number;
    char section;
    double marks;
};

struct student_tight {
    double marks;
    int roll_number;
    char grade;
    char section;
};

struct date {
    int year;
    int month;
    int day;
};

static void swap_dates(struct date *const first, struct date *const second)
{
    const struct date held = *first;

    *first = *second;
    *second = held;
}

/* Ignores leap years and treats every month as 30 days. */
static int days_until_birthday(const struct date *const today,
                               const struct date *const birthday)
{
    const int today_number = (today->month - 1) * DAYS_PER_MONTH + today->day;
    const int birthday_number =
        (birthday->month - 1) * DAYS_PER_MONTH + birthday->day;
    const int difference = birthday_number - today_number;

    return difference >= 0 ? difference : difference + DAYS_PER_YEAR;
}

int main(void)
{
    printf("loose: size %zu  grade %zu  roll_number %zu  section %zu  marks %zu\n",
           sizeof(struct student_loose), offsetof(struct student_loose, grade),
           offsetof(struct student_loose, roll_number),
           offsetof(struct student_loose, section),
           offsetof(struct student_loose, marks));
    printf("tight: size %zu  marks %zu  roll_number %zu  grade %zu  section %zu\n",
           sizeof(struct student_tight), offsetof(struct student_tight, marks),
           offsetof(struct student_tight, roll_number),
           offsetof(struct student_tight, grade),
           offsetof(struct student_tight, section));

    struct date dates[DATE_COUNT] = {
        {2008, 3, 14}, {2009, 7, 1}, {2010, 12, 25},
    };

    swap_dates(&dates[0], &dates[2]);
    for (size_t index = 0; index < DATE_COUNT; index++) {
        printf("date %zu: %04d-%02d-%02d\n", index, dates[index].year,
               dates[index].month, dates[index].day);
    }

    const struct date today = {2025, 3, 10};
    const struct date birthday = {2008, 3, 14};
    const struct date passed = {2008, 1, 5};

    printf("days until birthday: %d (simple model)\n",
           days_until_birthday(&today, &birthday));
    printf("days until a birthday that has passed: %d\n",
           days_until_birthday(&today, &passed));
    return 0;
}
