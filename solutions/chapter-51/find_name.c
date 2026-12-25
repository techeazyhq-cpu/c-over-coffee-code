/* Exercise 42: find_name returns an index or -1, and main uses the result
   without checking. Build: gcc -std=c11 -Wall -Wextra -g -O0 */
#include <stdio.h>
#include <string.h>

#define NAME_COUNT 3

static int find_name(const char *const names[], const int count,
                     const char name[])
{
    for (int i = 0; i < count; i++) {
        if (strcmp(names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

int main(void)
{
    const char *const names[NAME_COUNT] = {"Asha", "Ben", "Chitra"};
    const int table_numbers[NAME_COUNT] = {4, 2, 7};
    const int index = find_name(names, NAME_COUNT, "Meera");

    printf("table %d\n", table_numbers[index]);    /* BUG: index may be -1 */
    return 0;
}
