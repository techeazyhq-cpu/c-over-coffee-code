/* Exercise 33: stack_of_ints.c (Chapter 33) rewritten in the C23 style.
   Build: gcc -std=c2x -Wall -Wextra -Wpedantic */
#include <stdio.h>

constexpr int STACK_CAPACITY = 8;           /* a typed constant, not a macro */

typedef struct {
    int    items[STACK_CAPACITY];
    size_t count;
} stack_of_ints_t;

/* [[nodiscard]]: ignoring "the stack was full" is now a warning. */
[[nodiscard]] static bool push(stack_of_ints_t *const stack, const int value)
{
    if (stack->count == STACK_CAPACITY) {
        return false;
    }
    stack->items[stack->count] = value;
    stack->count++;
    return true;
}

[[nodiscard]] static bool pop(stack_of_ints_t *const stack, int *const value)
{
    if (stack->count == 0) {
        return false;
    }
    stack->count--;
    *value = stack->items[stack->count];
    return true;
}

int main(void)
{
    stack_of_ints_t stack = {};             /* empty braces: all zero */
    int value = 0;

    for (int number = 1; number <= STACK_CAPACITY + 1; number++) {
        if (!push(&stack, number * 10)) {
            printf("stack full at %d\n", number * 10);
        }
    }
    while (pop(&stack, &value)) {
        printf("popped %d\n", value);
    }
    printf("popping an empty stack: %d\n", pop(&stack, &value));
    return 0;
}
