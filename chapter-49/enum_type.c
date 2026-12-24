#include <stdio.h>

enum size_old { SMALL_OLD, MEDIUM_OLD, LARGE_OLD };
enum size_new : unsigned char { SMALL, MEDIUM, LARGE };   /* C23 */

int main(void)
{
    printf("sizeof(enum size_old) = %zu\n", sizeof(enum size_old));
    printf("sizeof(enum size_new) = %zu\n", sizeof(enum size_new));
    return 0;
}
