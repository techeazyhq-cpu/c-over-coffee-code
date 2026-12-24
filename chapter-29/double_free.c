#include <stdlib.h>

int main(void)
{
    int *const unit = malloc(sizeof *unit);

    if (unit == NULL) {
        return 1;
    }
    *unit = 5;
    free(unit);
    free(unit);
    return 0;
}
