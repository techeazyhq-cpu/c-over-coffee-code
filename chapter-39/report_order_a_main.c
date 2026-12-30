#include <stdbool.h>
#include <stddef.h>

#include "report_incomplete.h"

int main(void)
{
    return report_fits(3, 10) ? 0 : 1;
}
