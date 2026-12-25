#include <stdio.h>

/* a NULL holder means "no slip to blank", so do nothing. */
static void clear_slip(int **const slip_holder)
{
    if (slip_holder == NULL) {
        return;
    }
    *slip_holder = NULL;
}

/* Point a slip somewhere new */
static void aim_slip(const int **const slip_holder, const int *const new_house)
{
    *slip_holder = new_house;
}

/* the only change from pick_cheaper is "<=" becoming ">=". */
static void pick_dearer(const int **const chosen_holder,
                        const int *const first_slip,
                        const int *const second_slip)
{
    *chosen_holder = (*first_slip >= *second_slip) ? first_slip : second_slip;
}

static void pick_cheaper(const int **const chosen_holder,
                         const int *const first_slip,
                         const int *const second_slip)
{
    *chosen_holder = (*first_slip <= *second_slip) ? first_slip : second_slip;
}

/* A gets B's house, B gets C's house, C gets A's old house. */
static void rotate_slips(const int **const a_holder, const int **const b_holder,
                         const int **const c_holder)
{
    const int *const first_slip = *a_holder;

    *a_holder = *b_holder;
    *b_holder = *c_holder;
    *c_holder = first_slip;
}

int main(void)
{
    int latte_price = 5;
    int *price_slip = &latte_price;

    clear_slip(&price_slip);
    clear_slip(&price_slip);       /* the second call changes nothing */
    clear_slip(NULL);              /* and a NULL holder is safe too */
    printf("slip is %s\n", price_slip == NULL ? "blank" : "set");

    const int latte = 5;
    const int mocha = 6;
    const int espresso = 4;
    const int *slip = &latte;

    printf("looking at %d\n", *slip);
    aim_slip(&slip, &mocha);
    printf("looking at %d\n", *slip);

    pick_dearer(&slip, &latte, &mocha);
    printf("dearer of latte and mocha: %d\n", *slip);

    const int *cheapest = NULL;
    pick_cheaper(&cheapest, &latte, &mocha);       /* cheaper of two */
    pick_cheaper(&cheapest, cheapest, &espresso);  /* cheaper of that and third */
    printf("cheapest of three: %d\n", *cheapest);

    const int *a = &latte;
    const int *b = &mocha;
    const int *c = &espresso;
    rotate_slips(&a, &b, &c);
    printf("after rotate: a sees %d, b sees %d, c sees %d\n", *a, *b, *c);

    /* three stars reach the same price. */
    int price = 5;
    int *price_one = &price;
    int **price_two = &price_one;
    int ***price_three = &price_two;
    ***price_three = 8;
    printf("price is now %d\n", price);
    return 0;
}
