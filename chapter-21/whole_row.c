#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    printf("marks           = %p\n", (const void *)marks);
    printf("&marks          = %p\n", (const void *)&marks);
    printf("marks + 1       = %p   (one locker along)\n",
           (const void *)(marks + 1));
    printf("&marks + 1      = %p   (one whole row along)\n",
           (const void *)(&marks + 1));
    return 0;
}
