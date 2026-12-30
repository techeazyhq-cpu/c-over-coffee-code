#include <stdio.h>

#define ESCAPE_CODE (-1)
#define STOPPER 0
#define ROW_SIZE 4

int main(void)
{
    /* Items end at the STOPPER.
     * ESCAPE_CODE means: take the next item as plain data. */
    const int row[ROW_SIZE] = {12, 7, ESCAPE_CODE, STOPPER};
    const int *walker = row;
    int total = 0;

    while (*walker != STOPPER) {
        if (*walker == ESCAPE_CODE) {
            walker++;
            if (*walker == STOPPER) {
                break;
            }
        }
        total += *walker;
        walker++;
    }

    printf("total = %d\n", total);
    return 0;
}
