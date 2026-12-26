/* Public newlib e_log.c; fdlibm word macros are written out below. */
#include "common.h"

/* libm e_log.c (__ieee754_log), verbatim as newlib carries it
 * (ee/newlib/libm/math/e_log.c):
 *
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 *
 * The do { } while (0) blocks are fdlibm's own EXTRACT_WORDS,
 * GET_HIGH_WORD and SET_HIGH_WORD macros, written out (libm/common/fdlibm.h,
 * little-endian arm), as math_sqrt_double (e_sqrt.c) does. */

typedef union {
    f64 value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} log_ieee_double_shape_type;

static const f64
ln2_hi  =  6.93147180369123816490e-01,	/* 3fe62e42 fee00000 */
ln2_lo  =  1.90821492927058770002e-10,	/* 3dea39ef 35793c76 */
two54   =  1.80143985094819840000e+16,  /* 43500000 00000000 */
Lg1 = 6.666666666666735130e-01,  /* 3FE55555 55555593 */
Lg2 = 3.999999999940941908e-01,  /* 3FD99999 9997FA04 */
Lg3 = 2.857142874366239149e-01,  /* 3FD24924 94229359 */
Lg4 = 2.222219843214978396e-01,  /* 3FCC71C5 1D8E78AF */
Lg5 = 1.818357216161805012e-01,  /* 3FC74664 96CB03DE */
Lg6 = 1.531383769920937332e-01,  /* 3FC39A09 D078C69F */
Lg7 = 1.479819860511658591e-01;  /* 3FC2F112 DF3E5244 */

static const f64 zero   =  0.0;

/* Works out the natural logarithm of a number. */
f64 __ieee754_log(f64 x) {
	f64 half_square,fraction,ratio,ratio_sq,poly,ratio_pow4,even_terms,odd_terms,exponent_value;
	s32 exponent,high_word,i,j;
	u32 low_word;

	do {
	    log_ieee_double_shape_type ew_u;
	    ew_u.value = (x);
	    (high_word) = ew_u.parts.msw;
	    (low_word) = ew_u.parts.lsw;
	} while (0);

	exponent=0;
	if (high_word < 0x00100000) {			/* x < 2**-1022  */
	    if (((high_word&0x7fffffff)|low_word)==0)
		return -two54/zero;		/* log(+-0)=-inf */
	    if (high_word<0) return (x-x)/zero;	/* log(-#) = NaN */
	    exponent -= 54; x *= two54; /* subnormal number, scale up x */
	    do {
		log_ieee_double_shape_type gh_u;
		gh_u.value = (x);
		(high_word) = gh_u.parts.msw;
	    } while (0);
	}
	if (high_word >= 0x7ff00000) return x+x;
	exponent += (high_word>>20)-1023;
	high_word &= 0x000fffff;
	i = (high_word+0x95f64)&0x100000;
	do {	/* normalize x or x/2 */
	    log_ieee_double_shape_type sh_u;
	    sh_u.value = (x);
	    sh_u.parts.msw = (high_word|(i^0x3ff00000));
	    (x) = sh_u.value;
	} while (0);
	exponent += (i>>20);
	fraction = x-1.0;
	if((0x000fffff&(2+high_word))<3) {	/* |f| < 2**-20 */
	    if(fraction==zero) if(exponent==0) return zero;  else {exponent_value=(double)exponent;
				 return exponent_value*ln2_hi+exponent_value*ln2_lo;}
	    poly = fraction*fraction*(0.5-0.33333333333333333*fraction);
	    if(exponent==0) return fraction-poly; else {exponent_value=(double)exponent;
                     return exponent_value*ln2_hi-((poly-exponent_value*ln2_lo)-fraction);}
	}
	ratio = fraction/(2.0+fraction);
	exponent_value = (double)exponent;
	ratio_sq = ratio*ratio;
	i = high_word-0x6147a;
	ratio_pow4 = ratio_sq*ratio_sq;
	j = 0x6b851-high_word;
	even_terms= ratio_pow4*(Lg2+ratio_pow4*(Lg4+ratio_pow4*Lg6));
	odd_terms= ratio_sq*(Lg1+ratio_pow4*(Lg3+ratio_pow4*(Lg5+ratio_pow4*Lg7)));
	i |= j;
	poly = odd_terms+even_terms;
	if(i>0) {
	    half_square=0.5*fraction*fraction;
	    if(exponent==0) return fraction-(half_square-ratio*(half_square+poly)); else
		     return exponent_value*ln2_hi-((half_square-(ratio*(half_square+poly)+exponent_value*ln2_lo))-fraction);
	} else {
	    if(exponent==0) return fraction-ratio*(fraction-poly); else
		     return exponent_value*ln2_hi-((ratio*(fraction-poly)-exponent_value*ln2_lo)-fraction);
	}
}
