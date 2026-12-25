#include <stdio.h>
#include <time.h>

#define TEXT_SIZE 64

int main(void)
{
    const time_t now = time(NULL);
    const struct tm *const moment = localtime(&now);
    char text[TEXT_SIZE];

    if (moment == NULL) {
        return 1;
    }
    if (strftime(text, sizeof text, "%Y-%m-%d %H:%M:%S", moment) == 0) {
        return 1;
    }
    printf("with strftime: %s\n", text);
    printf("by hand      : %04d-%02d-%02d %02d:%02d:%02d\n",
           moment->tm_year + 1900, moment->tm_mon + 1, moment->tm_mday,
           moment->tm_hour, moment->tm_min, moment->tm_sec);
    return 0;
}
