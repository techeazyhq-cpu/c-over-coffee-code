#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static int failures = 0;

/* Compares two ints. On failure it prints "FAIL: " and your message (made
 * from the format and the extra values), then the two numbers. */
__attribute__((format(printf, 3, 4)))
static bool assert_equal(const int expected, const int actual,
                         const char format[], ...)
{
    if (expected == actual) {
        return true;
    }
    failures++;
    fputs("FAIL: ", stderr);

    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);

    fprintf(stderr, " (expected %d, got %d)\n", expected, actual);
    return false;
}

static int add_cents(const int left, const int right)
{
    return left + right;
}

int main(void)
{
    assert_equal(7, add_cents(3, 4), "3 + 4");
    assert_equal(10, add_cents(350, 650), "%d + %d is wrong", 350, 650);
    assert_equal(1000, add_cents(350, 650), "%s total", "morning");
    printf("%d failure%s\n", failures, failures == 1 ? "" : "s");
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
