#include <stdio.h>

#define CLASS_SIZE 5

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    for (int i = 0; i < CLASS_SIZE; i++) {
        printf("marks[%d] = %d   lives at %p\n",
               i, marks[i], (const void *)&marks[i]);
    }
    return 0;
}
