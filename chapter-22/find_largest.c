#include <stddef.h>
#include <stdio.h>

#define CLASS_SIZE 5

/* Returns a pointer to the largest mark, or NULL when count is zero. */
const int *find_largest(const int *const marks, const size_t count)
{
    if (count == 0) {
        return NULL;
    }

    const int *largest = &marks[0];
    for (size_t i = 1; i < count; i++) {
        if (marks[i] > *largest) {
            largest = &marks[i];
        }
    }
    return largest;
}

int main(void)
{
    const int marks[CLASS_SIZE] = {72, 85, 91, 64, 78};

    const int *const best = find_largest(marks, CLASS_SIZE);
    if (best != NULL) {
        printf("largest mark is %d, in locker %td\n", *best, best - marks);
    }

    const int *const none = find_largest(marks, 0);
    printf("empty row gives %s\n", none == NULL ? "NULL" : "a pointer");
    return 0;
}
