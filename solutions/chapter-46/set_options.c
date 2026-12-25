#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/* Pairs: a name (const char *) and then a value (int). The list ends with a
 * NULL where a name should be. Every name needs its value. */
__attribute__((sentinel))
static void set_options(const char first_name[], ...)
{
    va_list pairs;
    va_start(pairs, first_name);

    const char *name = first_name;
    while (name != NULL) {
        const int value = va_arg(pairs, int);       /* the value of that name */

        printf("  option %-6s = %d\n", name, value);
        name = va_arg(pairs, const char *);         /* the next name or NULL */
    }
    va_end(pairs);
}

int main(void)
{
    puts("set_options(\"milk\", 1, \"sugar\", 2, NULL):");
    set_options("milk", 1, "sugar", 2, NULL);
    puts("set_options(\"milk\", NULL):   (a name and no value)");
    puts("  not run here: see the answer");
    return EXIT_SUCCESS;
}
