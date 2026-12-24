#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define LINE_SIZE 64

typedef int (*binary_op_t)(int, int);

struct operation {
    char symbol;
    const char *name;
    bool needs_nonzero_right;
    binary_op_t apply;
};

static int add(const int left, const int right)
{
    return left + right;
}

static int subtract(const int left, const int right)
{
    return left - right;
}

static int multiply(const int left, const int right)
{
    return left * right;
}

static int divide(const int left, const int right)
{
    return left / right;
}

static int remainder_of(const int left, const int right)
{
    return left % right;
}

static const struct operation operations[] = {
    { '+', "add",       false, add },
    { '-', "subtract",  false, subtract },
    { '*', "multiply",  false, multiply },
    { '/', "divide",    true,  divide },
    { '%', "remainder", true,  remainder_of },
};

#define OPERATION_COUNT (sizeof operations / sizeof operations[0])

static const struct operation *find_operation(const char symbol)
{
    for (size_t i = 0; i < OPERATION_COUNT; i++) {
        if (operations[i].symbol == symbol) {
            return &operations[i];
        }
    }
    return NULL;
}

int main(void)
{
    char line[LINE_SIZE];

    printf("calc> ");
    while (fgets(line, sizeof line, stdin) != NULL && line[0] != 'q') {
        int left = 0;
        int right = 0;
        char symbol = '\0';

        if (sscanf(line, "%d %c %d", &left, &symbol, &right) != 3) {
            puts("please type: number operator number");
        } else {
            const struct operation *const found = find_operation(symbol);

            if (found == NULL) {
                printf("I do not know the operator '%c'\n", symbol);
            } else if (found->needs_nonzero_right && right == 0) {
                printf("cannot %s by zero\n", found->name);
            } else {
                printf("%d %c %d = %d\n", left, symbol, right,
                       found->apply(left, right));
            }
        }
        printf("calc> ");
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
