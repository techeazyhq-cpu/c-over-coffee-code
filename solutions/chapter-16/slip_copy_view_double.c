#include <stdio.h>
static void show(double *slip){ printf("inside: slip itself %p, size of slip %zu, size of *slip %zu\n",(void*)&slip,sizeof slip,sizeof *slip); }
int main(void){ double price=2.5; double *p=&price; printf("main: price %p, slip %p, size of slip %zu\n",(void*)&price,(void*)&p,sizeof p); show(p); return 0; }
