#include <stdio.h>

#define CLASS_SIZE 4

/* Sort only the marks, the way a beginner would. The names stay behind. */
static void sort_marks_high_first(const size_t count, double marks[const])
{
    for (size_t i = 0; i + 1 < count; i++) {
        for (size_t j = i + 1; j < count; j++) {
            if (marks[j] > marks[i]) {
                const double held = marks[i];

                marks[i] = marks[j];
                marks[j] = held;
            }
        }
    }
}

int main(void)
{
    const char *const names[CLASS_SIZE] = {"Asha", "Ravi", "Meena", "Karthik"};
    double marks[CLASS_SIZE] = {78.5, 91.0, 85.5, 67.25};

    sort_marks_high_first(CLASS_SIZE, marks);
    for (size_t i = 0; i < CLASS_SIZE; i++) {
        printf("%-8s %6.2f\n", names[i], marks[i]);
    }
    return 0;
}
