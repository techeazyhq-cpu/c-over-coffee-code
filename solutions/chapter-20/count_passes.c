#include <stdio.h>

#define CLASS_SIZE 10
#define PASS_MARK 60

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78, 55, 49, 83, 67, 60};
    int passed = 0;

    for (int i = 0; i < CLASS_SIZE; i++) {
        if (marks[i] >= PASS_MARK) {
            passed++;
        }
    }

    printf("%d of %d students passed\n", passed, CLASS_SIZE);
    return 0;
}
