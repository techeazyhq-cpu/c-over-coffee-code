#include <stdio.h>

int total = 0;               /* global */

void show(void)
{
    int local = 0;           /* local */
    printf("local lives at %p, total lives at %p\n",
           (void *)&local, (void *)&total);
}

int main(void)
{
    show();
    show();
    return 0;
}
