#include <stdio.h>

int main(void)
{
    const double pi = 3.14159265358979;
    const int number = 42;
    const char word[] = "coffee";

    printf("[%f]\n", pi);
    printf("[%.2f]\n", pi);
    printf("[%10.3f]\n", pi);
    printf("[%-10.3f]\n", pi);
    printf("[%5d]\n", number);
    printf("[%-5d]\n", number);
    printf("[%05d]\n", number);
    printf("[%x] [%X] [%#x]\n", 255, 255, 255);
    printf("[%10s]\n", word);
    printf("[%.3s]\n", word);
    return 0;
}
