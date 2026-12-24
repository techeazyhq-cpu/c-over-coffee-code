#include "account_type.h"
#include "ledger_noguard.h"

int main(void)
{
    struct account one = {100};

    return (int)ledger_total(&one, 1) - 100;
}
