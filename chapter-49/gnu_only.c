#include <stdio.h>

/* Three habits that GCC accepts by default but the C standard does not. */

static int size_rank(const int cups)
{
    switch (cups) {
    case 1 ... 3:                 /* a range of cases: GNU extension */
        return 1;
    default:
        return 2;
    }
}

int main(void)
{
    const int mask = 0b1010;      /* binary literal: standard only since C23 */
    const int bigger = ({         /* statement expression: GNU extension */
        int doubled = mask * 2;
        doubled + 1;
    });

    printf("%d %d %d\n", size_rank(2), mask, bigger);
    return 0;
}
