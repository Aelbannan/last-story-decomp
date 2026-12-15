#ifndef _MSL_COMMON_ARITH_H
#define _MSL_COMMON_ARITH_H

#include <types.h>

typedef struct {
    int quot; /* quotient */
    int rem;  /* remainder */
} div_t;

static inline int abs(int __x) { int __mask = __x >> 31; return (__x ^ __mask) - __mask; }
long labs(long __x);
div_t div(s32 __numer, s32 __denom);

#endif
