#include <stdio.h>
#include <unistd.h>

char password[] = "latte-2026";      /* global: lives for the whole run */

void greet(void)
{
    printf("Welcome to the till system.\n");
}

int main(void)
{
    greet();
    printf("Running as process %d. Waiting...\n", getpid());
    fflush(stdout);
    sleep(20);
    return 0;
}
