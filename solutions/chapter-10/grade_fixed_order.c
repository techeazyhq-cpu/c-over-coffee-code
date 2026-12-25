#include <stdio.h>

/* Test the highest limit first, so each mark meets the right test first. */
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
    }
    return 'F';
}

int main(void)
{
    printf("95 marks earn grade %c\n", grade_for(95));
    printf("65 marks earn grade %c\n", grade_for(65));
    printf("30 marks earn grade %c\n", grade_for(30));
    return 0;
}
