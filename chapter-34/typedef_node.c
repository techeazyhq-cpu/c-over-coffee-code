#include <stdio.h>

/* A struct that points to another struct of its own kind. The nickname
   is announced first, so the struct can use it inside its own braces. */
typedef struct node node_t;

struct node {
    int value;
    node_t *next;
};

int main(void)
{
    node_t second = {20, NULL};
    node_t first = {10, &second};

    printf("%d then %d\n", first.value, first.next->value);
    return 0;
}
