#include <stdio.h>

static char grade_for(const int marks)
{
    switch (marks / 10) {
    case 10:
    case 9:
        return 'A';
    case 8:
    case 7:
        return 'B';
    case 6:
        return 'C';
    case 5:
    case 4:
        return 'D';
    default:
        return 'F';
    }
}

int main(void)
{
    printf("95 -> %c\n", grade_for(95));
    printf("78 -> %c\n", grade_for(78));
    printf("60 -> %c\n", grade_for(60));
    printf("45 -> %c\n", grade_for(45));
    printf("12 -> %c\n", grade_for(12));
    return 0;
}
