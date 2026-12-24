#include <stdio.h>
#include <time.h>

#define SECONDS_PER_DAY 86400

int main(void)
{
    /* Midnight at the start of 1 January 2000 (UTC) is 10957 days
       after the start of 1970. */
    const time_t new_year_2000 = (time_t)10957 * SECONDS_PER_DAY;
    const struct tm *const moment = gmtime(&new_year_2000);

    if (moment == NULL) {
        return 1;
    }
    printf("tm_year = %d\n", moment->tm_year);
    printf("tm_mon  = %d\n", moment->tm_mon);
    printf("tm_mday = %d\n", moment->tm_mday);

    /* The famous mistake: gluing "19" in front of a number of years. */
    printf("Wrong:   %d/%d/19%d\n",
           moment->tm_mday, moment->tm_mon, moment->tm_year);
    printf("Correct: %d/%d/%d\n",
           moment->tm_mday, moment->tm_mon + 1, moment->tm_year + 1900);
    return 0;
}
