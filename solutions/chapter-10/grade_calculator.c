#include <stdio.h>

#define MIN_MARKS 0
#define MAX_MARKS 100
#define STEP 5            /* every limit (40, 60, 75, 90) is a multiple of 5 */

static char grade_with_if(const int marks)
{
    if (marks >= 90) {
        return 'A';
    } else if (marks >= 75) {
        return 'B';
    } else if (marks >= 60) {
        return 'C';
    } else if (marks >= 40) {
        return 'D';
    }
    return 'F';
}

/* A switch needs exact values, so we sort the marks into steps of 5 first.
   A limit that is not a multiple of 5 would need an if inside a case. */
static char grade_with_switch(const int marks)
{
    switch (marks / STEP) {
    case 20:
    case 19:
    case 18:
        return 'A';
    case 17:
    case 16:
    case 15:
        return 'B';
    case 14:
    case 13:
    case 12:
        return 'C';
    case 11:
    case 10:
    case 9:
    case 8:
        return 'D';
    default:
        return 'F';
    }
}

int main(void)
{
    int marks = 0;

    printf("Marks (0 to 100): ");
    if (scanf("%d", &marks) != 1) {
        printf("That was not a number.\n");
        return 1;
    }
    /* Guard clause: leave early, so the rest needs no nesting. */
    if (marks < MIN_MARKS || marks > MAX_MARKS) {
        printf("Marks must be between %d and %d\n", MIN_MARKS, MAX_MARKS);
        return 1;
    }

    printf("if version:     %c\n", grade_with_if(marks));
    printf("switch version: %c\n", grade_with_switch(marks));
    return 0;
}
