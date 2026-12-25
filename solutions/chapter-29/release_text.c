#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void release_text(char **const text_holder)
{
    free(*text_holder);
    *text_holder = NULL;
}

int main(void)
{
    char *text = malloc(8);

    if (text == NULL) {
        return 1;
    }
    strcpy(text, "latte");
    printf("text = %s\n", text);
    release_text(&text);
    printf("after release_text: %p\n", (void *)text);
    release_text(&text);
    printf("second release is safe\n");
    return 0;
}
