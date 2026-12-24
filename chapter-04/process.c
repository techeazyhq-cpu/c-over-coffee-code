#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("I am process number %d\n", (int)getpid());
    return 0;
}
