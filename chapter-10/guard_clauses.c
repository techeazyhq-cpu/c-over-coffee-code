#include <stdio.h>

static int can_serve_nested(const int cups, const int beans_left, const int is_open)
{
    int result = 0;

    if (is_open) {
        if (cups > 0) {
            if (beans_left >= cups) {
                result = 1;
            }
        }
    }
    return result;
}

static int can_serve_guarded(const int cups, const int beans_left, const int is_open)
{
    if (!is_open) {
        return 0;
    }
    if (cups <= 0) {
        return 0;
    }
    if (beans_left < cups) {
        return 0;
    }
    return 1;
}

int main(void)
{
    printf("nested : %d %d\n", can_serve_nested(2, 5, 1), can_serve_nested(9, 5, 1));
    printf("guarded: %d %d\n", can_serve_guarded(2, 5, 1), can_serve_guarded(9, 5, 1));
    return 0;
}
