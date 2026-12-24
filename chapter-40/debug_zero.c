#include <stdio.h>

int main(void)
{
#ifdef DEBUG
    printf("#ifdef says: debug is on\n");
#else
    printf("#ifdef says: debug is off\n");
#endif

#if DEBUG
    printf("#if says:    debug is on\n");
#else
    printf("#if says:    debug is off\n");
#endif
    return 0;
}
