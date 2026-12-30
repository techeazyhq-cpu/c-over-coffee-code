#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <unistd.h>

#define WAIT_SECONDS 2

int main(void)
{
    puts("sleeping");
    sleep(WAIT_SECONDS);
    return 0;
}
