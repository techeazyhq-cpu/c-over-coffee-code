#include "report_bad.h"

#include <stdbool.h>
#include <stddef.h>

int main(void)
{
    return report_fits(3, 10) ? 0 : 1;
}
