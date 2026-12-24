#define MAX(a, b) (((a) > (b)) ? (a) : (b))

int pick_best(const int a, const int b, const int c, const int d)
{
    return MAX(a, MAX(b, MAX(c, d)));
}
