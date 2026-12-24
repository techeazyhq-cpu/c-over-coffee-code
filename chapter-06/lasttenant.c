#include <stdio.h>

void earlier(void)
{
    int old = 12345;
    printf("earlier() stored %d\n", old);
}

void later(void)
{
    int fresh;                     /* never given a value */
    printf("later() found   %d\n", fresh);
}

int main(void)
{
    earlier();
    later();
    return 0;
}
