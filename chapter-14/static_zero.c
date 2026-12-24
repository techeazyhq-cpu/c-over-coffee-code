#include <stdio.h>

void show_both(void)
{
    static int remembered;   /* no initializer: static memory starts at 0 */

    remembered++;
    printf("remembered = %d\n", remembered);
}

int main(void)
{
    show_both();
    show_both();
    return 0;
}
