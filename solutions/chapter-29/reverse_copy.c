#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A reversed copy of text. The caller frees it. */
static char *reverse_copy(const char text[])
{
    const size_t length = strlen(text);
    char *const reversed = malloc(length + 1);

    if (reversed == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < length; index++) {
        reversed[index] = text[length - 1 - index];
    }
    reversed[length] = '\0';
    return reversed;
}

int main(void)
{
    const char *const tests[] = {"latte", "a", ""};

    for (size_t index = 0; index < 3; index++) {
        char *const reversed = reverse_copy(tests[index]);

        if (reversed == NULL) {
            return 1;
        }
        printf("[%s] -> [%s]\n", tests[index], reversed);
        free(reversed);
    }
    return 0;
}
