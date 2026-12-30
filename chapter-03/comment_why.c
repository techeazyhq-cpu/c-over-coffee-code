#include <stdio.h>

int main(void)
{
    /* Bad: says what the line already says. */
    printf("Hello, Narmadha!\n");   /* print hello */

    /* Good: says why, which the code cannot say. */
    return 0;   /* the build script treats 0 as "success" */
}
