#include <stdio.h>
#include <string.h>
#include <unistd.h>

void login(void)
{
    char password[] = "latte-2026";  /* local: lives only during login() */
    printf("Checking a password of %zu letters...\n", strlen(password));
}

int main(void)
{
    login();
    printf("Running as process %d. login() has finished. Waiting...\n", getpid());
    fflush(stdout);
    sleep(20);
    return 0;
}
