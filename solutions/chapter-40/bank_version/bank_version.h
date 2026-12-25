#ifndef BANK_VERSION_H
#define BANK_VERSION_H

/* Put this in the bank project's include/ folder (next to bank.h). */
#define BANK_VERSION_MAJOR 1
#define BANK_VERSION_MINOR 2
#define BANK_VERSION_PATCH 0

#define BANK_STRINGIZE_STEP(x) #x
#define BANK_STRINGIZE(x) BANK_STRINGIZE_STEP(x)

#define BANK_VERSION                              \
    BANK_STRINGIZE(BANK_VERSION_MAJOR) "."        \
    BANK_STRINGIZE(BANK_VERSION_MINOR) "."        \
    BANK_STRINGIZE(BANK_VERSION_PATCH)

#endif /* BANK_VERSION_H */
