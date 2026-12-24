#include <stdint.h>
#include <stdio.h>
#include <time.h>

#define MOMENT_TEXT_SIZE 32

/* The whole program decides in ONE line how wide a timestamp is. */
#ifdef NARROW_STAMPS
typedef int32_t stamp_t;
#else
typedef int64_t stamp_t;
#endif

static stamp_t add_seconds(const stamp_t start, const int64_t seconds)
{
    return (stamp_t)((int64_t)start + seconds);
}

static void print_stamp(const char label[const], const stamp_t stamp)
{
    char text[MOMENT_TEXT_SIZE];
    const time_t moment = (time_t)stamp;
    const struct tm *const calendar = gmtime(&moment);

    if (calendar == NULL ||
        strftime(text, sizeof text, "%Y-%m-%d %H:%M:%S", calendar) == 0) {
        printf("%-18s: (cannot show it)\n", label);
        return;
    }
    printf("%-18s: %s UTC  (%lld)\n", label, text, (long long)stamp);
}

int main(void)
{
    const stamp_t last_safe_second = INT32_MAX;
    const stamp_t one_later = add_seconds(last_safe_second, 1);

    printf("sizeof(stamp_t) = %zu\n", sizeof(stamp_t));
    print_stamp("last 32-bit second", last_safe_second);
    print_stamp("one second later", one_later);
    return 0;
}
