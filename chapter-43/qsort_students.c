#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 16
#define STUDENT_COUNT 6

typedef struct {
    char name[NAME_SIZE];
    int marks;
} student_t;

/* Highest marks first. Equal marks: names in alphabetical order. */
static int compare_students(const void *const first, const void *const second)
{
    const student_t *const left = first;
    const student_t *const right = second;

    if (left->marks != right->marks) {
        return (left->marks < right->marks) - (left->marks > right->marks);
    }
    return strcmp(left->name, right->name);
}

int main(void)
{
    student_t students[STUDENT_COUNT] = {
        { "Meera", 82 }, { "Ravi", 91 }, { "Anil", 82 },
        { "Divya", 75 }, { "Kiran", 91 }, { "Latha", 68 },
    };

    qsort(students, STUDENT_COUNT, sizeof students[0], compare_students);
    for (size_t i = 0; i < STUDENT_COUNT; i++) {
        printf("%-6s %d\n", students[i].name, students[i].marks);
    }
    return EXIT_SUCCESS;
}
