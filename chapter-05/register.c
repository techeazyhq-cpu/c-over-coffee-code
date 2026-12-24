#include <stdio.h>

int main(void)
{
    unsigned int reg_no = 2026004217;
    unsigned char age = 19;
    float marks = 87.5f;
    double fees = 45250.75;
    char grade = 'A';

    printf("Registration no: %u\n", reg_no);
    printf("Age:             %d\n", age);
    printf("Marks:           %.1f\n", marks);
    printf("Fees:            %.2f\n", fees);
    printf("Grade:           %c\n", grade);
    return 0;
}
