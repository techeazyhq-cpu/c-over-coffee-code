#include <stdio.h>

#define MIN_SIZE 1
#define MAX_SIZE 12

static void table_with_for(const int size)
{
    for (int row = 1; row <= size; row++) {
        for (int column = 1; column <= size; column++) {
            printf("%4d", row * column);
        }
        printf("\n");
    }
}

static void table_with_while(const int size)
{
    int row = 1;

    while (row <= size) {
        int column = 1;
        while (column <= size) {
            printf("%4d", row * column);
            column++;
        }
        printf("\n");
        row++;
    }
}

static void table_with_do_while(const int size)
{
    int row = 1;

    do {
        int column = 1;
        do {
            printf("%4d", row * column);
            column++;
        } while (column <= size);
        printf("\n");
        row++;
    } while (row <= size);   /* size is at least 1, so one lap is always right */
}

/* Asks again until the user types a whole number from 1 to 12. */
static int ask_for_size(void)
{
    int size = 0;
    int items_read = 0;

    do {
        printf("Table size (%d to %d): ", MIN_SIZE, MAX_SIZE);
        items_read = scanf("%d", &size);
        if (items_read == EOF) {
            return 0;                 /* no more input: give up */
        }
        if (items_read != 1) {
            int letter = getchar();   /* throw away the bad line */
            while (letter != '\n' && letter != EOF) {
                letter = getchar();
            }
        }
    } while (items_read != 1 || size < MIN_SIZE || size > MAX_SIZE);
    return size;
}

int main(void)
{
    const int size = ask_for_size();

    if (size == 0) {
        return 1;
    }
    table_with_for(size);
    printf("\n");
    table_with_while(size);
    printf("\n");
    table_with_do_while(size);
    return 0;
}
