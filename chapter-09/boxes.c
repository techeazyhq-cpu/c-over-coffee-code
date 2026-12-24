#include <stdio.h>

#define BISCUITS_PER_BOX 5

static int full_boxes(const int biscuits)
{
    return biscuits / BISCUITS_PER_BOX;
}

static int loose_biscuits(const int biscuits)
{
    return biscuits % BISCUITS_PER_BOX;
}

int main(void)
{
    const int biscuits = 17;

    printf("%d biscuits make %d full boxes and %d loose ones\n",
           biscuits, full_boxes(biscuits), loose_biscuits(biscuits));
    return 0;
}
