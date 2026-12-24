#include <stdio.h>

int main(void)
{
    int *slip = NULL;

    if (slip == NULL) {
        printf("The slip is blank. There is no house to visit.\n");
    } else {
        printf("The house holds %d\n", *slip);
    }
    return 0;
}
