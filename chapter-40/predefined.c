#include <stdio.h>

int main(void)
{
    printf("file:    %s\n", __FILE__);
    printf("line:    %d\n", __LINE__);
    printf("func:    %s\n", __func__);
    printf("standard: %ld\n", __STDC_VERSION__);
    printf("built:   %s at %s\n", __DATE__, __TIME__);
    return 0;
}
