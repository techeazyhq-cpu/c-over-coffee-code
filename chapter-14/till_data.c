/* till_data.c: the file that DEFINES the jar */
int till_total = 0;                   /* definition: the jar is made here */

void add_sale(const int amount)
{
    till_total += amount;
}
