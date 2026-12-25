#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STAMP_SIZE 64
#define OPENING_TIME 1800000000    /* seconds since 1970-01-01 00:00:00 UTC */

int main(void)
{
    const time_t opening = OPENING_TIME;
    struct tm parts;
    char stamp[STAMP_SIZE];

    if (gmtime_r(&opening, &parts) == NULL) {
        return EXIT_FAILURE;
    }
    printf("tm_year %d, tm_mon %d, tm_mday %d, tm_wday %d, tm_yday %d\n",
           parts.tm_year, parts.tm_mon, parts.tm_mday, parts.tm_wday,
           parts.tm_yday);
    strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", &parts);
    printf("ISO style:   %s\n", stamp);
    strftime(stamp, sizeof stamp, "%A, %d %B %Y", &parts);
    printf("long style:  %s\n", stamp);

    /* mktime reads its fields as LOCAL time, so we measure both ends with it. */
    struct tm start = parts;
    const time_t base = mktime(&start);

    /* mktime repairs out-of-range fields: 15 January plus 30 days. */
    parts.tm_mday += 30;
    const time_t later = mktime(&parts);

    strftime(stamp, sizeof stamp, "%Y-%m-%d", &parts);
    printf("15 Jan + 30: %s\n", stamp);
    printf("difference:  %.0f seconds (%.0f days)\n", difftime(later, base),
           difftime(later, base) / (24 * 60 * 60));
    return EXIT_SUCCESS;
}
