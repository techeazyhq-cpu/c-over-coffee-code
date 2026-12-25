#include <stdlib.h>

/* Does NOT compile cleanly: this is the lesson. */
static void release(void **const holder)
{
    free(*holder);
    *holder = NULL;
}

int main(void)
{
    char *text = malloc(8);

    release(&text);
    return 0;
}
