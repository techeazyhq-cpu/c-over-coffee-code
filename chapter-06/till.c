extern int cups_sold;             /* declaration: the jar lives in shop.c */

void reset_till(void)
{
    cups_sold = 0;                /* changes the very same jar */
}
