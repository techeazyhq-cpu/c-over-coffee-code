#include <stdio.h>

#define ROW_SIZE 5

int shop_totals[ROW_SIZE];

int main(void)
{
    const int full[ROW_SIZE] = {10, 20, 30, 40, 50};
    const int partial[ROW_SIZE] = {10, 20};
    const int all_zero[ROW_SIZE] = {0};
    const int counted[] = {7, 8, 9};

    printf("full      :");
    for (int i = 0; i < ROW_SIZE; i++) {
        printf(" %d", full[i]);
    }
    printf("\npartial   :");
    for (int i = 0; i < ROW_SIZE; i++) {
        printf(" %d", partial[i]);
    }
    printf("\nall_zero  :");
    for (int i = 0; i < ROW_SIZE; i++) {
        printf(" %d", all_zero[i]);
    }
    printf("\nshop_totals (global, no braces):");
    for (int i = 0; i < ROW_SIZE; i++) {
        printf(" %d", shop_totals[i]);
    }
    printf("\ncounted has %zu lockers\n", sizeof counted / sizeof counted[0]);
    return 0;
}
