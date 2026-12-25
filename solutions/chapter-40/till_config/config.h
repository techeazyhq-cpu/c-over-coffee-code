#ifndef CONFIG_H
#define CONFIG_H

/* Defaults for the till. Override them on the command line:
   gcc -DTAX_PERCENT=12 -DCURRENCY_SIGN='"Rs "' till.c */

#ifndef TAX_PERCENT
#define TAX_PERCENT 5
#endif

#ifndef CURRENCY_SIGN
#define CURRENCY_SIGN "$"
#endif

#if TAX_PERCENT < 0 || TAX_PERCENT > 100
#error "TAX_PERCENT must be between 0 and 100"
#endif

#endif /* CONFIG_H */
