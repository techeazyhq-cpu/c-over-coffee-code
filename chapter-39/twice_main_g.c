#include "account_type_g.h"
#include "ledger.h"

int main(void)
{
    struct account one = {100};

    return (int)ledger_total(&one, 1) - 100;
}
