#include <stdio.h>

int main(void)
{
    int first_number = 0;
    int second_number = 0;

    printf("Type two whole numbers: ");
    scanf("%d %d", &first_number, &second_number);
    printf("%d + %d = %d\n", first_number, second_number,
           first_number + second_number);
    return 0;
}
