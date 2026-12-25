#include <stdio.h>

static int can_serve(const int is_open, const int has_beans, const int cups)
{
    if (!is_open) {
        return 0;
    }
    if (!has_beans) {
        return 0;
    }
    if (cups <= 0) {
        return 0;
    }
    return 1;
}

int main(void)
{
    printf("%d %d %d %d\n", can_serve(1, 1, 3), can_serve(0, 1, 3),
           can_serve(1, 0, 3), can_serve(1, 1, 0));
    return 0;
}
