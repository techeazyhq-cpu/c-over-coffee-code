#include <stdio.h>
#include <string.h>

#define NAME_SIZE 18
#define PATH "raw_student.bin"
#define LEFTOVER_BYTE 0xAA

typedef struct {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
} student_t;

int main(void)
{
    student_t asha;

    /* Pretend this memory was used before: fill it with a pattern. */
    memset(&asha, LEFTOVER_BYTE, sizeof asha);
    strcpy(asha.name, "Asha");
    asha.roll_number = 101;
    asha.marks = 78.5;

    FILE *const file = fopen(PATH, "wb");

    if (file == NULL) {
        perror(PATH);
        return 1;
    }

    const size_t written = fwrite(&asha, sizeof asha, 1, file);

    if (fclose(file) != 0 || written != 1) {
        fprintf(stderr, "could not save %s\n", PATH);
        return 1;
    }
    printf("sizeof(student_t) = %zu, but the fields add up to %zu\n",
           sizeof asha, sizeof asha.name + sizeof asha.roll_number +
                            sizeof asha.marks);
    return 0;
}
