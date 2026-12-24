#include <stdio.h>

static void greet(const int is_member, const int has_coupon)
{
    if (is_member) {
        if (has_coupon) {
            printf("Member with coupon: 20 percent off\n");
        }
    } else {
        printf("Not a member: full price\n");
    }
}

int main(void)
{
    greet(0, 0);
    greet(1, 0);
    return 0;
}
