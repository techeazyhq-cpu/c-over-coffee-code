/* The same checks after someone moves marks to the top: the build stops. */
#include <assert.h>
#include <stddef.h>

typedef struct {
    double marks;
    char   name[18];
    int    roll_number;
} student_t;

static_assert(offsetof(student_t, marks) > offsetof(student_t, name),
              "marks must come after name");

int main(void)
{
    return 0;
}
