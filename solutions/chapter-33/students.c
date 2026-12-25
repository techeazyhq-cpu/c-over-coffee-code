#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 18
#define CLASS_SIZE 5

enum sort_choice { BY_MARKS, BY_NAME, BY_ROLL };

struct student {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
};

static struct student make_student(const char name[], const int roll_number,
                                   const double marks)
{
    struct student student = {.roll_number = roll_number, .marks = marks};

    snprintf(student.name, sizeof student.name, "%s", name);
    return student;
}

static void print_student(const struct student *const student)
{
    printf("  %-8s roll %3d  marks %6.2f\n", student->name,
           student->roll_number, student->marks);
}

static void print_list(const size_t count, const struct student list[const])
{
    for (size_t index = 0; index < count; index++) {
        print_student(&list[index]);
    }
}

static double average_marks(const size_t count, const struct student list[const])
{
    double total = 0.0;

    for (size_t index = 0; index < count; index++) {
        total += list[index].marks;
    }
    return count == 0 ? 0.0 : total / (double)count;
}

/* The pointer points INTO the caller's array, which outlives this call,
   so it is safe. It would not be safe to point at a local of this function. */
static const struct student *highest_marks(const size_t count,
                                           const struct student list[const])
{
    const struct student *best = NULL;

    for (size_t index = 0; index < count; index++) {
        if (best == NULL || list[index].marks > best->marks) {
            best = &list[index];
        }
    }
    return best;
}

static const struct student *find_by_roll(const size_t count,
                                          const struct student list[const],
                                          const int roll_number)
{
    for (size_t index = 0; index < count; index++) {
        if (list[index].roll_number == roll_number) {
            return &list[index];
        }
    }
    return NULL;
}

static int comes_before(const enum sort_choice choice,
                        const struct student *const left,
                        const struct student *const right)
{
    switch (choice) {
    case BY_NAME:
        return strcmp(left->name, right->name) < 0;
    case BY_ROLL:
        return left->roll_number < right->roll_number;
    case BY_MARKS:
    default:
        return left->marks > right->marks;
    }
}

static void swap_students(struct student *const first,
                          struct student *const second)
{
    const struct student held = *first;

    *first = *second;
    *second = held;
}

static void sort_students(const size_t count, struct student list[const],
                          const enum sort_choice choice)
{
    for (size_t i = 0; i + 1 < count; i++) {
        size_t best = i;

        for (size_t j = i + 1; j < count; j++) {
            if (comes_before(choice, &list[j], &list[best])) {
                best = j;
            }
        }
        if (best != i) {
            swap_students(&list[i], &list[best]);
        }
    }
}

static void insertion_sort(const size_t count, struct student list[const],
                           const enum sort_choice choice)
{
    for (size_t i = 1; i < count; i++) {
        const struct student held = list[i];
        size_t position = i;

        while (position > 0 && comes_before(choice, &held, &list[position - 1])) {
            list[position] = list[position - 1];
            position--;
        }
        list[position] = held;
    }
}

static void reverse_students(const size_t count, struct student list[const])
{
    for (size_t index = 0; index < count / 2; index++) {
        swap_students(&list[index], &list[count - 1 - index]);
    }
}

/* A heap copy of the whole array. The caller frees it. */
static struct student *copy_all(const size_t count,
                                const struct student list[const])
{
    struct student *const copy = malloc(count * sizeof *copy);

    if (copy != NULL) {
        memcpy(copy, list, count * sizeof *copy);
    }
    return copy;
}

static void dump_hex(const void *const data, const size_t size)
{
    const unsigned char *const bytes = data;

    for (size_t offset = 0; offset < size; offset += 16) {
        printf("%04zx ", offset);
        for (size_t index = offset; index < offset + 16 && index < size; index++) {
            printf(" %02x", bytes[index]);
        }
        printf("\n");
    }
}

int main(void)
{
    struct student class_list[CLASS_SIZE] = {
        make_student("Asha", 103, 78.5), make_student("Ravi", 102, 91.0),
        make_student("Meena", 105, 85.5), make_student("Karthik", 101, 91.0),
        make_student("Divya", 104, 67.25),
    };

    printf("average %.2f\n", average_marks(CLASS_SIZE, class_list));

    const struct student *const best = highest_marks(CLASS_SIZE, class_list);

    printf("highest:\n");
    print_student(best);
    printf("highest of nobody: %s\n",
           highest_marks(0, class_list) == NULL ? "NULL" : "?");

    const struct student *const found = find_by_roll(CLASS_SIZE, class_list, 105);

    printf("roll 105: %s, roll 999: %s\n", found ? found->name : "none",
           find_by_roll(CLASS_SIZE, class_list, 999) ? "found" : "none");

    printf("by name:\n");
    sort_students(CLASS_SIZE, class_list, BY_NAME);
    print_list(CLASS_SIZE, class_list);
    printf("by roll number (insertion sort):\n");
    insertion_sort(CLASS_SIZE, class_list, BY_ROLL);
    print_list(CLASS_SIZE, class_list);
    printf("reversed:\n");
    reverse_students(CLASS_SIZE, class_list);
    print_list(CLASS_SIZE, class_list);

    struct student *const copy = copy_all(CLASS_SIZE, class_list);

    if (copy == NULL) {
        return 1;
    }
    copy[0].marks = 0.0;
    printf("original first: %.2f, copy first: %.2f\n", class_list[0].marks,
           copy[0].marks);
    free(copy);

    struct student marked;

    memset(&marked, 0xAA, sizeof marked);
    strcpy(marked.name, "Asha");
    marked.roll_number = 101;
    marked.marks = 78.5;
    printf("a student filled with aa first:\n");
    dump_hex(&marked, sizeof marked);
    return 0;
}
