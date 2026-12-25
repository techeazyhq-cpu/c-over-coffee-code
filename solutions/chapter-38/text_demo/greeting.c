#include "greeting.h"

#include <stdio.h>

#include "text.h"

#define BADGE_SIZE 8

void greeting_show(const char name[])
{
    char badge[BADGE_SIZE];

    copy_text(badge, sizeof badge, name);
    printf("Hello, %s!\n", badge);
}
