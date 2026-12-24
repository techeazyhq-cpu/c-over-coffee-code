#include <stdio.h>

#define LINE_SIZE 64
#define SECOND_WORD_OFFSET 6L

int main(void)
{
    FILE *const file = fopen("orders.txt", "r");

    if (file == NULL) {
        perror("orders.txt");
        return 1;
    }

    char line[LINE_SIZE];

    fgets(line, sizeof line, file);
    printf("after one line, position = %ld\n", ftell(file));

    fseek(file, 0, SEEK_END);
    printf("end of file,   position = %ld (the file size)\n", ftell(file));

    fseek(file, SECOND_WORD_OFFSET, SEEK_SET);
    printf("jump to byte %ld, next letter = '%c'\n",
           SECOND_WORD_OFFSET, fgetc(file));

    rewind(file);
    fgets(line, sizeof line, file);
    printf("after rewind, first line again: %s", line);
    fclose(file);
    return 0;
}
