#include <stdio.h>

#define SAMPLE_PATH "orders.txt"
#define LINE_SIZE 64

int main(void)
{
    FILE *const first = fopen(SAMPLE_PATH, "r");
    FILE *const second = fopen(SAMPLE_PATH, "r");

    if (first == NULL || second == NULL) {
        perror(SAMPLE_PATH);
        return 1;
    }

    char line[LINE_SIZE];

    fgets(line, sizeof line, first);
    printf("first  read : %s", line);
    fgets(line, sizeof line, first);
    printf("first  read : %s", line);
    fgets(line, sizeof line, second);
    printf("second read : %s", line);
    printf("positions   : first = %ld, second = %ld\n", ftell(first),
           ftell(second));
    fclose(first);
    fclose(second);
    return 0;
}
