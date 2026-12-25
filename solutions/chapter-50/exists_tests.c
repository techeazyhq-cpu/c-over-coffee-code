/* Exercise 32: tests for exists_in_table with the right loop.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -fsanitize=address,undefined */
#include <stdbool.h>
#include <stdio.h>

static bool exists_in_table(const int table[const], const size_t count, const int wanted)
{
    for (size_t index = 0; index < count; index++) {
        if (table[index] == wanted) {
            return true;
        }
    }
    return false;
}

static int failures = 0;

static void check(const char name[const], const bool actual, const bool expected)
{
    if (actual != expected) {
        failures++;
    }
    printf("%-22s %s\n", name, actual == expected ? "ok" : "FAILED");
}

int main(void)
{
    const int table[] = {10, 20, 30, 40};
    const size_t count = sizeof table / sizeof table[0];
    const int nothing[1] = {0};

    check("first item", exists_in_table(table, count, 10), true);
    check("last item", exists_in_table(table, count, 40), true);
    check("middle item", exists_in_table(table, count, 20), true);
    check("missing item", exists_in_table(table, count, 99), false);
    check("empty table", exists_in_table(nothing, 0, 0), false);
    check("empty, NULL pointer", exists_in_table(NULL, 0, 5), false);
    printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
