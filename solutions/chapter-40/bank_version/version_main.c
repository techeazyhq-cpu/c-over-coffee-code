/* Shows the version lines as they would appear at the top of the bank's main.c. */
#include <stdio.h>

#include "bank_version.h"

int main(void)
{
    printf("cafe bank version %s\n", BANK_VERSION);
    printf("built on %s at %s\n", __DATE__, __TIME__);
    return 0;
}
