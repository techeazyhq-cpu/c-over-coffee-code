/* Exercises 46 and 47: print_date and days_between. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATE_TEXT_SIZE 64
#define SMALL_TEXT_SIZE 10
#define NOON_HOUR 12
#define SECONDS_PER_DAY 86400.0
#define FIRST_YEAR_OFFSET 1900

static void print_date_into(const time_t when, char out_text[], const size_t size)
{
    struct tm parts;

    if (gmtime_r(&when, &parts) == NULL) {
        snprintf(out_text, size, "(bad time)");
        return;
    }
    if (strftime(out_text, size, "%A, %d %B %Y, %H:%M", &parts) == 0) {
        /* 0 means the text did not fit; the contents are then undefined. */
        snprintf(out_text, size, "(too long)");
    }
}

static void print_date(const time_t when)
{
    char text[DATE_TEXT_SIZE];

    print_date_into(when, text, sizeof text);
    puts(text);
}

/* Returns -1 for text that is not a real date written YYYY-MM-DD. */
static int days_between(const char first[], const char second[], long *const out_days)
{
    int year[2];
    int month[2];
    int day[2];
    char extra;
    const char *const texts[2] = { first, second };
    time_t moments[2];

    for (size_t i = 0; i < 2; i++) {
        if (sscanf(texts[i], "%4d-%2d-%2d%c", &year[i], &month[i], &day[i], &extra) != 3) {
            return -1;
        }

        struct tm parts;

        memset(&parts, 0, sizeof parts);
        parts.tm_year = year[i] - FIRST_YEAR_OFFSET;
        parts.tm_mon = month[i] - 1;
        parts.tm_mday = day[i];
        parts.tm_hour = NOON_HOUR;      /* noon: a daylight-saving shift cannot move the day */
        parts.tm_isdst = -1;
        moments[i] = mktime(&parts);
        if (moments[i] == (time_t)-1
            || parts.tm_mday != day[i] || parts.tm_mon != month[i] - 1) {
            return -1;                  /* mktime repaired an impossible date such as 02-30 */
        }
    }
    *out_days = (long)(difftime(moments[1], moments[0]) / SECONDS_PER_DAY + (moments[1] >= moments[0] ? 0.5 : -0.5));
    return 0;
}

static void show_days(const char first[], const char second[])
{
    long days = 0;

    if (days_between(first, second, &days) != 0) {
        printf("%s to %s: not a valid pair of dates\n", first, second);
    } else {
        printf("%s to %s: %ld days\n", first, second, days);
    }
}

int main(void)
{
    const time_t opening = 1800000000;
    char tiny[SMALL_TEXT_SIZE];

    print_date(opening);
    print_date(opening + 4 * 86400);
    print_date_into(opening, tiny, sizeof tiny);
    printf("buffer of %d bytes: %s\n", SMALL_TEXT_SIZE, tiny);

    show_days("2028-02-28", "2028-03-01");      /* across a leap day: 2 */
    show_days("2027-02-28", "2027-03-01");      /* no leap day: 1 */
    show_days("2026-12-24", "2027-01-15");
    show_days("2027-01-15", "2026-12-24");      /* backwards: negative */
    show_days("2024-01-01", "2025-01-01");      /* a leap year: 366 */
    show_days("2026-03-01", "2026-04-01");      /* the month of a clock change in many places */
    show_days("2027-02-30", "2027-03-01");      /* not a real date */
    show_days("2027-2-3x", "2027-03-01");
    return EXIT_SUCCESS;
}
