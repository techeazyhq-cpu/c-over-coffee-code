#include <stdio.h>

static char grade_for(const int marks)
{
    if (marks >= 40) {
        return 'D';
    } else if (marks >= 60) {
        return 'C';
    } else if (marks >= 75) {
        return 'B';
    } else if (marks >= 90) {
        return 'A';
    } else {
        return 'F';
    }
}

int main(void)
{
    printf("95 marks earn grade %c\n", grade_for(95));
    printf("65 marks earn grade %c\n", grade_for(65));
    printf("30 marks earn grade %c\n", grade_for(30));
    return 0;
}
