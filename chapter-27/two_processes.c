#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int cups_sold = 10;

static void report(const char *const who)
{
    printf("%-6s cups_sold is at %p and holds %d\n",
           who, (const void *)&cups_sold, cups_sold);
}

int main(void)
{
    report("before");
    fflush(stdout);

    const pid_t child = fork();
    if (child < 0) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (child == 0) {
        cups_sold = 99;
        report("child");
        return EXIT_SUCCESS;
    }

    waitpid(child, NULL, 0);
    report("parent");
    return EXIT_SUCCESS;
}
