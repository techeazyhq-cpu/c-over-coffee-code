#include <stdio.h>
#include <stdlib.h>

#include "parse_args.h"

int main(const int argc, char *const argv[])
{
    double left = 0.0;
    double right = 0.0;

    if (argc != 4 || argv[2][1] != '\0' || !parse_double(argv[1], &left)
        || !parse_double(argv[3], &right)) {
        fprintf(stderr, "usage: %s number operator number  (+ - x /)\n", argv[0]);
        return EXIT_FAILURE;
    }
    switch (argv[2][0]) {
    case '+':
        printf("%g\n", left + right);
        break;
    case '-':
        printf("%g\n", left - right);
        break;
    case 'x':
        printf("%g\n", left * right);
        break;
    case '/':
        if (right == 0.0) {
            fprintf(stderr, "%s: cannot divide by zero\n", argv[0]);
            return EXIT_FAILURE;
        }
        printf("%g\n", left / right);
        break;
    default:
        fprintf(stderr, "%s: unknown operator \"%s\"\n", argv[0], argv[2]);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
