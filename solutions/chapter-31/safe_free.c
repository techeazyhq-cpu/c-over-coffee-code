#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ORDER_COUNT 8

/* Frees the block that *slot points to, then sets *slot to NULL.
   Call it as safe_free(&pointer). slot is the address of any object pointer.
   memcpy is used so that the pointer types do not clash (see Chapter 19). */
static void safe_free(void *const slot)
{
    void *unit = NULL;

    memcpy(&unit, slot, sizeof unit);
    free(unit);
    unit = NULL;
    memcpy(slot, &unit, sizeof unit);
}

int main(void)
{
    int *orders = malloc(ORDER_COUNT * sizeof *orders);

    if (orders == NULL) {
        return 1;
    }
    orders[0] = 10;
    safe_free(&orders);
    safe_free(&orders); /* the second call is now harmless: free(NULL) */
    printf("orders is now %p\n", (void *)orders);
    return 0;
}
