#include <stdio.h>
#include <stdlib.h>

#include "bank.h"

static void show_balance(const bank_account_t *const account)
{
    char text[CENTS_TEXT_SIZE];

    cents_to_text(bank_balance(account), text, sizeof text);
    printf("%s has %s after %d transactions\n", bank_owner(account), text,
           bank_transaction_count(account));
}

static void report(const char *const what, const bank_status_t status)
{
    printf("%-18s -> %s\n", what, bank_status_text(status));
}

int main(void)
{
    bank_account_t *account = bank_open("Narmadha");

    if (account == NULL) {
        fprintf(stderr, "cannot open the account\n");
        return EXIT_FAILURE;
    }

    report("deposit 100.00", bank_deposit(account, 10000));
    report("withdraw 30.50", bank_withdraw(account, 3050));
    report("withdraw 500.00", bank_withdraw(account, 50000));
    report("deposit -5.00", bank_deposit(account, -500));
    show_balance(account);

    report("interest 2.50%", bank_add_interest(account, 250));
    show_balance(account);

    printf("open accounts: %d\n", bank_open_accounts());
    bank_close(&account);
    printf("open accounts: %d, pointer is %s\n", bank_open_accounts(),
           account == NULL ? "NULL" : "not NULL");
    return EXIT_SUCCESS;
}
