#include <stdio.h>
#include <stdlib.h>

#define ORDER_COUNT 3
#define NOTE_BYTES 100

static void take_order(const int number)
{
    char *const note = malloc(NOTE_BYTES);

    if (note == NULL) {
        return;
    }
    snprintf(note, NOTE_BYTES, "order %d: one latte", number);
    printf("%s\n", note);
    /* Oops: no free(note) here. The key is lost when the function ends. */
}

int main(void)
{
    for (int number = 1; number <= ORDER_COUNT; number++) {
        take_order(number);
    }
    return 0;
}
