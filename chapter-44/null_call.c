#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*hook_t)(void);

static void run_hook_unchecked(const hook_t hook)
{
    hook();
}

static void run_hook_checked(const hook_t hook)
{
    if (hook == NULL) {
        puts("no hook set, nothing to do");
        return;
    }
    hook();
}

int main(const int argc, const char *const argv[])
{
    const hook_t hook = NULL;

    if (argc > 1 && strcmp(argv[1], "checked") == 0) {
        run_hook_checked(hook);
    } else {
        puts("calling the hook without a check...");
        fflush(stdout);
        run_hook_unchecked(hook);
    }
    return EXIT_SUCCESS;
}
