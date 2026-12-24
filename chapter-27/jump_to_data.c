#include <stdio.h>

int main(void)
{
    const unsigned char not_code[] = {0xC3};
    void (*const run)(void) = (void (*)(void))not_code;

    printf("About to run bytes that live in the stack...\n");
    run();
    printf("Back again\n");
    return 0;
}
