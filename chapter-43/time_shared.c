#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    const time_t first_time = 0;
    const time_t second_time = 86400 * 365;

    const struct tm *const first = gmtime(&first_time);
    const struct tm *const second = gmtime(&second_time);

    printf("first  points to %p, year %d\n", (const void *)first,
           first->tm_year + 1900);
    printf("second points to %p, year %d\n", (const void *)second,
           second->tm_year + 1900);
    return EXIT_SUCCESS;
}
