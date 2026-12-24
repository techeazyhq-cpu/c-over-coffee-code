#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

typedef int (*binary_op_t)(int, int);

static int add(const int left, const int right)
{
    return left + right;
}

static int subtract(const int left, const int right)
{
    return left - right;
}

static void on_signal(const int signal_number)
{
    (void)signal_number;
}

/* five declarations to read right to left */
static int (*one_pointer)(int, int) = add;
int *not_a_pointer(int, int);                         /* a prototype! */
static int (*table[2])(int, int) = { add, subtract };
static binary_op_t same_table[2] = { add, subtract };
static void (*(*install)(int, void (*)(int)))(int) = signal;

int main(void)
{
    printf("one_pointer(4, 2)  = %d\n", one_pointer(4, 2));
    printf("table[1](4, 2)     = %d\n", table[1](4, 2));
    printf("same_table[0](4,2) = %d\n", same_table[0](4, 2));
    printf("sizeof table       = %zu bytes\n", sizeof table);
    printf("old handler is SIG_DFL: %d\n",
           install(SIGUSR1, on_signal) == SIG_DFL);
    return EXIT_SUCCESS;
}
