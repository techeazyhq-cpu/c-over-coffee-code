#include <stdio.h>

#define MINUTES_PER_HOUR 60

static void print_duration(const int total_minutes)
{
    const int hours = total_minutes / MINUTES_PER_HOUR;
    const int minutes = total_minutes % MINUTES_PER_HOUR;

    printf("%d hours %d minutes\n", hours, minutes);
}

int main(void)
{
    print_duration(135);
    return 0;
}
