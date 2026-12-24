#include <setjmp.h>
#include <stdio.h>

int main(void)
{
    jmp_buf checkpoint;
    int plain_visits = 0;
    volatile int safe_visits = 0;

    if (setjmp(checkpoint) == 0) {
        plain_visits = 5;
        safe_visits = 5;
        longjmp(checkpoint, 1);
    }

    printf("plain_visits = %d\n", plain_visits);
    printf("safe_visits  = %d\n", safe_visits);
    return 0;
}
