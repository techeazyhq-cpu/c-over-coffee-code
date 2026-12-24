#include <stdio.h>

/* A tag and a nickname together, in one go. */
typedef enum order_state {
    ORDER_PLACED,
    ORDER_BREWING,
    ORDER_READY
} order_state_t;

/* No tag at all: the nickname is the only name. Fine when nothing else
   will ever need to say "struct something". */
typedef struct {
    int number;
    order_state_t state;
} order_t;

int main(void)
{
    order_t order = {.number = 7, .state = ORDER_BREWING};

    printf("order %d is in state %d\n", order.number, order.state);
    printf("sizeof(order_t) = %zu\n", sizeof(order_t));
    return 0;
}
