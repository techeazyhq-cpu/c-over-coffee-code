#include <stdio.h>

/* Boundary test: both versions must agree for every mark 0..100. */
#define main grade_main
#include "grade_calculator.c"
#undef main

int main(void)
{
    int differences = 0;

    for (int marks = 0; marks <= 100; marks++) {
        if (grade_with_if(marks) != grade_with_switch(marks)) {
            printf("different at %d\n", marks);
            differences++;
        }
    }
    const int edges[] = {39, 40, 41, 59, 60, 61, 74, 75, 76, 89, 90, 91};
    for (size_t i = 0; i < sizeof edges / sizeof edges[0]; i++) {
        printf("%3d -> %c\n", edges[i], grade_with_if(edges[i]));
    }
    printf("%d differences\n", differences);
    return differences;
}
