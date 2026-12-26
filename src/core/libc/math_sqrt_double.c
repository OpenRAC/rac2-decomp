#include "common.h"

/* libm e_sqrt.c, verbatim as newlib carries it
   (build/sdk-compiler-build/source/ee/newlib/libm/math/e_sqrt.c):
 *
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 *
 * The do { } while (0) in each of the two blocks below is fdlibm's own
 * EXTRACT_WORDS and INSERT_WORDS macro, written out (libm/common/fdlibm.h,
 * little-endian arm), as the neighbouring math_is_finite_double does.
 *
 * `double` is the 64-bit DFmode soft-float type here, so x*x+x compiles to
 * dpmul/dpadd, (x-x)/(x-x) to dpsub/dpdiv, and the two comparisons against
 * `one` to dpcmp (libgcc.a dp-bit.o, matched next door). `one` and `tiny`
 * are folded: retail materialises 1.0 as ori 0xFFC0 + dsll32 14. */

typedef union {
    f64 value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;

static const f64 one = 1.0, tiny = 1.0e-300;

/* Works out the square root of a number. */
f64 math_sqrt_double(f64 x) {
    f64 result;
    s32 sign = (int)0x80000000;
    u32 r, t1, s1, low_word, q1;
    s32 high_word, s0, q, exponent, t, i;

    do {
        ieee_double_shape_type ew_u;
        ew_u.value = (x);
        (high_word) = ew_u.parts.msw;
        (low_word) = ew_u.parts.lsw;
    } while (0);

    /* take care of Inf and NaN */
    if ((high_word & 0x7ff00000) == 0x7ff00000) {
        return x * x + x; /* sqrt(NaN)=NaN, sqrt(+inf)=+inf sqrt(-inf)=sNaN */
    }
    /* take care of zero */
    if (high_word <= 0) {
        if (((high_word & (~sign)) | low_word) == 0)
            return x; /* sqrt(+-0) = +-0 */
        else if (high_word < 0)
            return (x - x) / (x - x); /* sqrt(-ve) = sNaN */
    }
    /* normalize x */
    exponent = (high_word >> 20);
    if (exponent == 0) { /* subnormal x */
        while (high_word == 0) {
            exponent -= 21;
            high_word |= (low_word >> 11);
            low_word <<= 21;
        }
        for (i = 0; (high_word & 0x00100000) == 0; i++)
            high_word <<= 1;
        exponent -= i - 1;
        high_word |= (low_word >> (32 - i));
        low_word <<= i;
    }
    exponent -= 1023; /* unbias exponent */
    high_word = (high_word & 0x000fffff) | 0x00100000;
    if (exponent & 1) { /* odd m, double x to make it even */
        high_word += high_word + ((low_word & sign) >> 31);
        low_word += low_word;
    }
    exponent >>= 1; /* m = [m/2] */

    /* generate sqrt(x) bit by bit */
    high_word += high_word + ((low_word & sign) >> 31);
    low_word += low_word;
    q = q1 = s0 = s1 = 0; /* [q,q1] = sqrt(x) */
    r = 0x00200000;       /* r = moving bit from right to left */

    while (r != 0) {
        t = s0 + r;
        if (t <= high_word) {
            s0 = t + r;
            high_word -= t;
            q += r;
        }
        high_word += high_word + ((low_word & sign) >> 31);
        low_word += low_word;
        r >>= 1;
    }

    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if ((t < high_word) || ((t == high_word) && (t1 <= low_word))) {
            s1 = t1 + r;
            if (((t1 & sign) == sign) && (s1 & sign) == 0)
                s0 += 1;
            high_word -= t;
            if (low_word < t1)
                high_word -= 1;
            low_word -= t1;
            q1 += r;
        }
        high_word += high_word + ((low_word & sign) >> 31);
        low_word += low_word;
        r >>= 1;
    }

    /* use floating add to find out rounding direction */
    if ((high_word | low_word) != 0) {
        result = one - tiny; /* trigger inexact flag */
        if (result >= one) {
            result = one + tiny;
            if (q1 == (u32)0xffffffff) {
                q1 = 0;
                q += 1;
            } else if (result > one) {
                if (q1 == (u32)0xfffffffe)
                    q += 1;
                q1 += 2;
            } else
                q1 += (q1 & 1);
        }
    }
    high_word = (q >> 1) + 0x3fe00000;
    low_word = q1 >> 1;
    if ((q & 1) == 1)
        low_word |= sign;
    high_word += (exponent << 20);
    do {
        ieee_double_shape_type iw_u;
        iw_u.parts.msw = (high_word);
        iw_u.parts.lsw = (low_word);
        (result) = iw_u.value;
    } while (0);
    return result;
}
