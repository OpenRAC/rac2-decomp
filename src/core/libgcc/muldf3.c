#include "names.h"
/* Adapted from public GNU GCC fp-bit.c (_fpmul_parts and dpmul, double configuration).
 * https://github.com/gcc-mirror/gcc/blob/17b916df3d859b72736d537f6c2a98b2d76decf8/gcc/config/fp-bit.c
 * RAC2 adaptation updated on 21 October 2026. This distribution uses the GPLv3
 * text in ../../LICENSE under the upstream "or later" permission.
 * The record is shared with the existing double packer and its callers.
 */
/* This is a software floating point library which can be used instead of
   the floating point routines in libgcc1.c for targets without hardware
   floating point.
 Copyright (C) 1994, 1995, 1996, 1997, 1998 free Software Foundation, Inc.

This file is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
free Software Foundation; either version 2, or (at your option) any
later version.

In addition to the permissions in the GNU General Public License, the
free Software Foundation gives you unlimited permission to link the
compiled version of this file with other programs, and to distribute
those programs without any restriction coming from the use of this
file.  (The General Public License restrictions do apply in other
respects; for example, they cover modification of the file, and
distribution when not linked into another program.)

This file is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING.  If not, write to
the free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

/* This implements IEEE 754 format arithmetic, but does not provide a
   mechanism for setting the rounding mode, or for generating or handling
   exceptions.

   The original code by Steve Chamberlain, hacked by Mark Eichin and Jim
   Wilson, all of Cygnus Support.  */

#include "double_parts.h"
#include "names.h"

extern void fp_unpack_double(double *, DoubleParts *);
extern double fp_pack_double(DoubleParts *);
extern DoubleParts g_double_parts_nan;   /* fp-bit.c's function-static `thenan` */

/* Says whether an unpacked double is zero. */
static __inline__ int double_parts_iszero(DoubleParts *parts) { return parts->kind == 2; }
/* Says whether an unpacked double is a signalling or quiet not-a-number. */
static __inline__ int double_parts_isnan(DoubleParts *parts) { return parts->kind == 0 || parts->kind == 1; }
/* Says whether an unpacked double is an infinity. */
static __inline__ int double_parts_isinf(DoubleParts *parts) { return parts->kind == 4; }

/* Multiplies two unpacked doubles: forms the 128-bit product of the fractions, normalizes it and
   rounds. Returns the result record, except that not-a-number, zero and infinity cases return
   one of the inputs, and zero times infinity returns the shared not-a-number. */
static __inline__ DoubleParts *dp_mul_parts(DoubleParts *lhs, DoubleParts *rhs,
                                            DoubleParts *result) {
    unsigned long long product_low = 0;
    unsigned long long product_high = 0;

    if (double_parts_isnan(lhs)) { lhs->sign = lhs->sign != rhs->sign; return lhs; }
    if (double_parts_isnan(rhs)) { rhs->sign = lhs->sign != rhs->sign; return rhs; }
    if (double_parts_isinf(lhs)) {
        if (double_parts_iszero(rhs)) return &g_double_parts_nan;
        lhs->sign = lhs->sign != rhs->sign; return lhs;
    }
    if (double_parts_isinf(rhs)) {
        if (double_parts_iszero(lhs)) return &g_double_parts_nan;
        rhs->sign = lhs->sign != rhs->sign; return rhs;
    }
    if (double_parts_iszero(lhs)) { lhs->sign = lhs->sign != rhs->sign; return lhs; }
    if (double_parts_iszero(rhs)) { rhs->sign = lhs->sign != rhs->sign; return rhs; }

    {
        unsigned long long lhs_low = lhs->fraction.ll & 0xffffffff;
        unsigned long long lhs_high = lhs->fraction.ll >> 32;
        unsigned long long rhs_low = rhs->fraction.ll & 0xffffffff;
        unsigned long long rhs_high = rhs->fraction.ll >> 32;
        unsigned long long low_low = rhs_low * lhs_low;
        unsigned long long cross_high_low = rhs_high * lhs_low;
        unsigned long long cross_low_high = rhs_low * lhs_high;
        unsigned long long high_high = rhs_high * lhs_high;
        unsigned long long sum_high = 0;
        unsigned long long sum_low = 0;
        unsigned long long cross_sum = cross_high_low + cross_low_high;

        if (cross_sum < cross_high_low) sum_high += 0x100000000LL;
        cross_high_low = (cross_sum << 32) & 0xffffffff00000000LL;
        sum_low = low_low + cross_high_low;
        if (sum_low < low_low) sum_high++;
        sum_high += ((cross_sum >> 32) & 0xffffffffL) + high_high;
        product_high = sum_high;
        product_low = sum_low;
    }

    result->exponent = lhs->exponent + rhs->exponent;
    result->sign = lhs->sign != rhs->sign;
    result->exponent += 4;

    while (product_high >= (unsigned long long)(1LL << 61)) {
        result->exponent++;
        if (product_high & 1) { product_low >>= 1; product_low |= 0x8000000000000000LL; }
        product_high >>= 1;
    }
    while (product_high < (unsigned long long)(1LL << 60)) {
        result->exponent--;
        product_high <<= 1;
        if (product_low & 0x8000000000000000LL) product_high |= 1;
        product_low <<= 1;
    }
    if ((product_high & 0xff) == 0x80) {
        if (product_high & (1 << 8))
            product_high += 0x7f + 1;
        else if (product_low)
            product_high += 0x7f + 1;
    }
    result->fraction.ll = product_high;
    result->kind = 3;
    return result;
}

/* Multiplies two doubles using software math. */
double __muldf3(double first, double second) {
    DoubleParts a, b, tmp;
    DoubleParts *res;

    fp_unpack_double(&first, &a);
    fp_unpack_double(&second, &b);
    res = dp_mul_parts(&a, &b, &tmp);
    return fp_pack_double(res);
}
