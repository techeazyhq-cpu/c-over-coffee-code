/* Exercise 40: stack_of_ints.c from Chapter 33 with ONE deliberate bug in push
   (> instead of ==). Find it with GDB. Build: gcc -std=c11 -Wall -Wextra -g -O0 */
#include <stdio.h>

#define STACK_CAPACITY 8

struct stack_of_ints {
    int items[STACK_CAPACITY];
    size_t count;
};

/* Returns 1 on success, 0 if the stack is full. Only items[count] and count
   change on a push. */
static int push(struct stack_of_ints *const stack, const int value)
{
    if (stack->count > STACK_CAPACITY) {
        return 0;
    }
    stack->items[stack->count] = value;
    stack->count++;
    return 1;
}

/* Returns 1 on success, 0 if the stack is empty. Only count changes. */
static int pop(struct stack_of_ints *const stack, int *const value)
{
    if (stack->count == 0) {
        return 0;
    }
    stack->count--;
    *value = stack->items[stack->count];
    return 1;
}

int main(void)
{
    struct stack_of_ints stack = {.count = 0};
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
