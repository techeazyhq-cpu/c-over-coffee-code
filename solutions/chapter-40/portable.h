#ifndef PORTABLE_H
#define PORTABLE_H

/* Tells the compiler (and the reader) that a parameter is unused on purpose.
   Evaluating the value and throwing it away counts as a use. */
#define UNUSED(x) ((void)(x))

#endif /* PORTABLE_H */
