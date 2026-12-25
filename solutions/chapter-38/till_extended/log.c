#include "log.h"

#include <stdio.h>

bool log_verbose = false;

void log_message(const char message[])
{
    if (log_verbose) {
        fprintf(stderr, "[till] %s\n", message);
    }
}
