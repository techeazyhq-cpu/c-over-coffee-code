/* till_private.c: same jar, but private to this file */
static int till_total = 0;            /* static at file level: private */

static int apply_tax(const int amount)
{
    return amount + amount / 10;
}

void add_sale(const int amount)
{
    till_total += apply_tax(amount);
}
