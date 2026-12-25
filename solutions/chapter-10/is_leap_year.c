#include <stdbool.h>
#include <stdio.h>

static bool is_leap_year(const int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int main(void)
{
    const int years[] = {1900, 2000, 2024, 2100};

    for (size_t i = 0; i < sizeof years / sizeof years[0]; i++) {
        printf("%d: %s\n", years[i], is_leap_year(years[i]) ? "leap" : "not leap");
    }
    return 0;
}
