#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Prints a message on stderr and ends the program. gcc knows that the
 * function never returns, so it does not warn about code after a call. */
__attribute__((format(printf, 1, 2), noreturn))
static void fatal(const char format[], ...)
{
    fputs("fatal: ", stderr);

    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);

    fputc('\n', stderr);
    exit(EXIT_FAILURE);
}

static int checked_divide(const int total, const int people)
{
    if (people == 0) {
        fatal("cannot split %d cents between %d people", total, people);
    }
    return total / people;          /* no "control reaches end" warning */
}

int main(const int argc, const char *const argv[])
{
    printf("1050 / 3 = %d\n", checked_divide(1050, 3));
    if (argc > 1 && strcmp(argv[1], "crash") == 0) {
        printf("%d\n", checked_divide(1050, 0));
    }
    puts("normal end");
    return EXIT_SUCCESS;
}
