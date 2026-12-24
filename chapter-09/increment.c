#include <stdio.h>

int main(void)
{
    int ticket = 5;

    printf("ticket++ hands back %d\n", ticket++);
    printf("ticket is now       %d\n", ticket);
    printf("++ticket hands back %d\n", ++ticket);
    printf("ticket is now       %d\n", ticket);
    return 0;
}
