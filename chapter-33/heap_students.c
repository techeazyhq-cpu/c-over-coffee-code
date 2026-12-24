#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 18

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

int main(void)
{
    const size_t count = 3;
    struct student *const list = calloc(count, sizeof *list);

    if (list == NULL) {
        return 1;
    }
    for (size_t i = 0; i < count; i++) {
        snprintf(list[i].name, sizeof list[i].name, "Student %zu", i + 1);
        list[i].roll_number = 200 + (int)i;
        list[i].marks = 50.0 + 10.0 * (double)i;
    }
    for (size_t i = 0; i < count; i++) {
        printf("%-10s roll %d marks %.1f\n",
               list[i].name, list[i].roll_number, list[i].marks);
    }
    free(list);
    return 0;
}
