/* Exercise 26: static_assert for the student struct.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic */
#include <assert.h>
#include <stdalign.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define NAME_SIZE 18

typedef struct {
    char   name[NAME_SIZE];
    int    roll_number;
    double marks;
    bool   passed;
} student_t;

/* name: 18 bytes, 2 bytes padding, roll_number at 20, marks at 24,
   passed at 32, then 7 bytes of tail padding: 40 in total. */
static_assert(sizeof(student_t) == 40, "student_t should be 40 bytes");
static_assert(offsetof(student_t, marks) > offsetof(student_t, name),
              "marks must come after name");
static_assert(offsetof(student_t, marks) % alignof(double) == 0,
              "marks must be aligned for a double");
static_assert(offsetof(student_t, name) == 0, "name must be the first field");

int main(void)
{
    printf("sizeof(student_t) = %zu\n", sizeof(student_t));
    printf("name at %zu, roll_number at %zu, marks at %zu, passed at %zu\n",
           offsetof(student_t, name), offsetof(student_t, roll_number),
           offsetof(student_t, marks), offsetof(student_t, passed));
    return 0;
}
