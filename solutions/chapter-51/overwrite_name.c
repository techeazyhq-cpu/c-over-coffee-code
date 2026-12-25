/* Exercise 33: a char array of size 4 next to an int. Build:
   gcc -std=c11 -Wall -Wextra -g -O0 -fno-stack-protector -fno-builtin */
#include <stdio.h>
#include <string.h>

#define CODE_SIZE 4

typedef struct {
    char code[CODE_SIZE];
    int  cups;
} order_t;

static void set_code(order_t *const order, const char text[])
{
    strcpy(order->code, text);         /* BUG: no size check */
}

int main(void)
{
    order_t order = {"abc", 12};

    set_code(&order, "espresso");
    printf("code %s, cups %d\n", order.code, order.cups);
    return 0;
}
