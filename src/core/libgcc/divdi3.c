#include "common.h"
/* GCC libgcc2.c and longlong.h, public GCC revision 31cf01446d (1999-09-09).
 * __mips__ umul_ppmm is the original runtime-library target primitive,
 * unchanged from public longlong.h:629-636. Other arithmetic is the active
 * L_divdi3/L_moddi3 module reconstructed from the same public sources.
 * GPL-2.0-or-later with the original libgcc linking exception below.
 * License text: upstream GCC COPYING; see also project THIRD_PARTY_NOTICES.md.
 * No proprietary SDK source is used.
 */
/* longlong.h -- definitions for mixed size 32/64 bit arithmetic.
   Copyright (C) 1991, 92, 94, 95, 96, 1997, 1998 free Software Foundation, Inc.

   This definition file is free software; you can redistribute it
   and/or modify it under the terms of the GNU General Public
   License as published by the free Software Foundation; either
   version 2, or (at your option) any later version.

   This definition file is distributed in the hope that it will be
   useful, but WITHOUT ANY WARRANTY; without even the implied
   warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
   See the GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the free Software
   Foundation, Inc., 59 Temple Place - Suite 330,
   Boston, MA 02111-1307, USA.  */


/* More subroutines needed by GCC output code on some machines.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1989, 92-98, 1999 free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */


typedef int SItype __attribute__ ((mode (SI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
typedef int word_type __attribute__ ((mode (__word__)));

struct DIstruct { SItype low, high; };
typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

#ifndef SI_TYPE_SIZE
#define SI_TYPE_SIZE 32
#endif
#define __BITS4 (SI_TYPE_SIZE / 4)
#define __ll_B (1L << (SI_TYPE_SIZE / 2))
#define __ll_lowpart(t) ((USItype) (t) % __ll_B)
#define __ll_highpart(t) ((USItype) (t) / __ll_B)

static const unsigned char __clz_tab[] = {
    0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
};

#define count_leading_zeros(count, x)                                                              \
    do {                                                                                           \
        USItype __xr = (x);                                                                        \
        USItype __a;                                                                               \
                                                                                                   \
        if (SI_TYPE_SIZE <= 32) {                                                                  \
            __a = __xr < ((USItype)1 << 2 * __BITS4)                                               \
                      ? (__xr < ((USItype)1 << __BITS4) ? 0 : __BITS4)                             \
                      : (__xr < ((USItype)1 << 3 * __BITS4) ? 2 * __BITS4 : 3 * __BITS4);          \
        } else {                                                                                   \
            for (__a = SI_TYPE_SIZE - 8; __a > 0; __a -= 8)                                        \
                if (((__xr >> __a) & 0xff) != 0)                                                   \
                    break;                                                                         \
        }                                                                                          \
                                                                                                   \
        (count) = SI_TYPE_SIZE - (__clz_tab[__xr >> __a] + __a);                                   \
    } while (0)

#define sub_ddmmss(sh, sl, ah, al, bh, bl)                                  \
    do {                                                                    \
        USItype __x;                                                        \
        __x = (al) - (bl);                                                  \
        (sh) = (ah) - (bh) - (__x > (al));                                  \
        (sl) = __x;                                                         \
    } while (0)

#define umul_ppmm(w1, w0, u, v) \
  __asm__ ("multu %2,%3"						\
	   : "=l" ((USItype) (w0)),					\
	     "=h" ((USItype) (w1))					\
	   : "d" ((USItype) (u)),					\
	     "d" ((USItype) (v)))
#define UMUL_TIME 10
#define UDIV_TIME 100

#define udiv_qrnnd(q, r, n1, n0, d)                                         \
    do {                                                                    \
        USItype __d1, __d0, __q1, __q0;                                     \
        USItype __r1, __r0, __m;                                            \
        __d1 = __ll_highpart (d);                                           \
        __d0 = __ll_lowpart (d);                                            \
                                                                            \
        __r1 = (n1) % __d1;                                                 \
        __q1 = (n1) / __d1;                                                 \
        __m = (USItype) __q1 * __d0;                                        \
        __r1 = __r1 * __ll_B | __ll_highpart (n0);                          \
        if (__r1 < __m) {                                                   \
            __q1--, __r1 += (d);                                            \
            if (__r1 >= (d))                                                \
                if (__r1 < __m)                                             \
                    __q1--, __r1 += (d);                                    \
        }                                                                   \
        __r1 -= __m;                                                        \
                                                                            \
        __r0 = __r1 % __d1;                                                 \
        __q0 = __r1 / __d1;                                                 \
        __m = (USItype) __q0 * __d0;                                        \
        __r0 = __r0 * __ll_B | __ll_lowpart (n0);                           \
        if (__r0 < __m) {                                                   \
            __q0--, __r0 += (d);                                            \
            if (__r0 >= (d))                                                \
                if (__r0 < __m)                                             \
                    __q0--, __r0 += (d);                                    \
        }                                                                   \
        __r0 -= __m;                                                        \
                                                                            \
        (q) = (USItype) __q1 * __ll_B | __q0;                               \
        (r) = __r0;                                                         \
    } while (0)

/* Returns the negation of a 64-bit number, computed on its two 32-bit halves. */
static inline DItype __negdi2 (DItype value) {
    DIunion negated;
    DIunion parts;

    parts.ll = value;

    negated.s.low = -parts.s.low;
    negated.s.high = -parts.s.high - ((USItype) negated.s.low > 0);

    return negated.ll;
}

/* Divides one unsigned 64-bit number by another using 32-bit halves. Returns the quotient and,
   when remainder_out is not null, stores the remainder there; a zero divisor divides by zero on
   purpose. */
static inline UDItype __udivmoddi4 (UDItype numerator, UDItype denominator, UDItype *remainder_out) {
    DIunion quotient;
    DIunion num, den;
    DIunion remainder;
    USItype den_low, den_high, num_low, num_high, num_top;
    USItype quot_low, quot_high;
    USItype back_shift, shift;

    num.ll = numerator;
    den.ll = denominator;

    den_low = den.s.low;
    den_high = den.s.high;
    num_low = num.s.low;
    num_high = num.s.high;

    if (den_high == 0) {
        if (den_low > num_high) {
            /* 0q = nn / 0D */

            count_leading_zeros (shift, den_low);

            if (shift != 0) {
                /* Normalize, i.e. make the most significant bit of the
                   denominator set.  */

                den_low = den_low << shift;
                num_high = (num_high << shift) | (num_low >> (SI_TYPE_SIZE - shift));
                num_low = num_low << shift;
            }

            udiv_qrnnd (quot_low, num_low, num_high, num_low, den_low);
            quot_high = 0;

            /* Remainder in n0 >> bm.  */
        } else {
            /* qq = NN / 0d */

            if (den_low == 0)
                den_low = 1 / den_low;	/* Divide intentionally by zero.  */

            count_leading_zeros (shift, den_low);

            if (shift == 0) {
                /* From (n1 >= d0) /\ (the most significant bit of d0 is set),
                   conclude (the most significant bit of n1 is set) /\ (the
                   leading quotient digit q1 = 1).

                   This special case is necessary, not an optimization.
                   (Shifts counts of SI_TYPE_SIZE are undefined.)  */

                num_high -= den_low;
                quot_high = 1;
            } else {
                /* Normalize.  */

                back_shift = SI_TYPE_SIZE - shift;

                den_low = den_low << shift;
                num_top = num_high >> back_shift;
                num_high = (num_high << shift) | (num_low >> back_shift);
                num_low = num_low << shift;

                udiv_qrnnd (quot_high, num_high, num_top, num_high, den_low);
            }

            /* n1 != d0...  */

            udiv_qrnnd (quot_low, num_low, num_high, num_low, den_low);

            /* Remainder in n0 >> bm.  */
        }

        if (remainder_out != 0) {
            remainder.s.low = num_low >> shift;
            remainder.s.high = 0;
            *remainder_out = remainder.ll;
        }
    } else {
        if (den_high > num_high) {
            /* 00 = nn / DD */

            quot_low = 0;
            quot_high = 0;

            /* Remainder in n1n0.  */
            if (remainder_out != 0) {
                remainder.s.low = num_low;
                remainder.s.high = num_high;
                *remainder_out = remainder.ll;
            }
        } else {
            /* 0q = NN / dd */

            count_leading_zeros (shift, den_high);
            if (shift == 0) {
                /* From (n1 >= d1) /\ (the most significant bit of d1 is set),
                   conclude (the most significant bit of n1 is set) /\ (the
                   quotient digit q0 = 0 or 1).

                   This special case is necessary, not an optimization.  */

                /* The condition on the next line takes advantage of that
                   n1 >= d1 (true due to program flow).  */
                if (num_high > den_high || num_low >= den_low) {
                    quot_low = 1;
                    sub_ddmmss (num_high, num_low, num_high, num_low, den_high, den_low);
                } else
                    quot_low = 0;

                quot_high = 0;

                if (remainder_out != 0) {
                    remainder.s.low = num_low;
                    remainder.s.high = num_high;
                    *remainder_out = remainder.ll;
                }
            } else {
                USItype product_high, product_low;
                /* Normalize.  */

                back_shift = SI_TYPE_SIZE - shift;

                den_high = (den_high << shift) | (den_low >> back_shift);
                den_low = den_low << shift;
                num_top = num_high >> back_shift;
                num_high = (num_high << shift) | (num_low >> back_shift);
                num_low = num_low << shift;

                udiv_qrnnd (quot_low, num_high, num_top, num_high, den_high);
                umul_ppmm (product_high, product_low, quot_low, den_low);

                if (product_high > num_high || (product_high == num_high && product_low > num_low)) {
                    quot_low--;
                    sub_ddmmss (product_high, product_low, product_high, product_low, den_high, den_low);
                }

                quot_high = 0;

                /* Remainder in (n1n0 - m1m0) >> bm.  */
                if (remainder_out != 0) {
                    sub_ddmmss (num_high, num_low, num_high, num_low, product_high, product_low);
                    remainder.s.low = (num_high << back_shift) | (num_low >> shift);
                    remainder.s.high = num_high >> shift;
                    *remainder_out = remainder.ll;
                }
            }
        }
    }

    quotient.s.low = quot_low;
    quotient.s.high = quot_high;
    return quotient.ll;
}

/* Divides one big signed number by another and returns the result. */
DItype __divdi3 (DItype dividend, DItype divisor) {
    word_type negate = 0;
    DIunion dividend_parts, divisor_parts;
    DItype quotient;

    dividend_parts.ll = dividend;
    divisor_parts.ll = divisor;

    if (dividend_parts.s.high < 0)
        negate = ~negate,
            dividend_parts.ll = __negdi2 (dividend_parts.ll);
    if (divisor_parts.s.high < 0)
        negate = ~negate,
            divisor_parts.ll = __negdi2 (divisor_parts.ll);

    quotient = __udivmoddi4 (dividend_parts.ll, divisor_parts.ll, (UDItype *) 0);
    if (negate)
        quotient = __negdi2 (quotient);

    return quotient;
}
