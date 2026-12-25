#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A new string with both texts joined. The caller frees it. */
static char *join_texts(const char first[], const char second[])
{
    const size_t first_length = strlen(first);
    const size_t second_length = strlen(second);
    char *const joined = malloc(first_length + second_length + 1);

    if (joined == NULL) {
        return NULL;
    }
    memcpy(joined, first, first_length);
    memcpy(joined + first_length, second, second_length + 1);
    return joined;
}

int main(void)
{
    char *const joined = join_texts("cold ", "coffee");

    if (joined == NULL) {
        return 1;
    }
    printf("%s\n", joined);
    free(joined);

    char *const empty = join_texts("", "");

    if (empty == NULL) {
        return 1;
    }
    printf("[%s]\n", empty);
    free(empty);
    return 0;
}
