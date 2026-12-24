#include <stdio.h>

#define CLASS_SIZE 5
#define STEP 2

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    for (size_t i = 0; i < CLASS_SIZE; i += STEP) {
        const int *walker = marks + i;
        printf("locker %zu holds %d\n", i, *walker);
    }
    return 0;
}
