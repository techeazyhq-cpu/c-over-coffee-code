#include <stdio.h>

static char grade_for(const int marks)
{
    if (marks >= 90) {
        return 'A';
    } else if (marks >= 75) {
        return 'B';
    } else if (marks >= 60) {
        return 'C';
    } else if (marks >= 40) {
        return 'D';
    } else {
        return 'F';
    }
}

int main(void)
{
    int marks = 0;

    printf("Marks (0 to 100): ");
    if (scanf("%d", &marks) != 1) {
        return 1;
    }
    printf("Grade: %c\n", grade_for(marks));
    return 0;
}
