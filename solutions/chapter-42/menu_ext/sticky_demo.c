/*
 * A loader whose ERROR PATH allocates. Failing only call N never finds the
 * bug (the message allocation is call N+1 and works). Failing from N onward
 * finds it at once.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fault.h"
#include "menu.h"

static char *make_message(const char path[], const status_t status)
{
    const size_t size = strlen(path) + strlen(status_text(status)) + 4;
    char *const message = malloc(size);

    snprintf(message, size, "%s: %s", path, status_text(status));  /* NULL? */
    return message;
}

static void load_and_report(const char path[])
{
    menu_t menu;
    load_error_t error;
    const status_t status = menu_load(path, &menu, &error);

    if (status != STATUS_OK) {
        char *const message = make_message(path, status);

        puts(message);
        free(message);
        return;
    }
    menu_free(&menu);
}

int main(const int argc, char *argv[])
{
    const int sticky = (argc > 1) && strcmp(argv[1], "--from-n-onward") == 0;

    for (unsigned long number = 1; number <= 4; number++) {
        if (sticky) {
            fault_fail_from(number);
        } else {
            fault_fail_at(number);
        }
        load_and_report("big_menu.txt");
    }
    puts("finished without a crash");
    return EXIT_SUCCESS;
}
