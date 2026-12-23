/* Public newlib libm/math/s_floor.c, fdlibm 5.1 (1993-09-24).
 * The scoped word macros are fdlibm.h's original little-endian forms.
 * Native double expressions retain the compiler's soft-float lowering.
 */

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

#include "common.h"

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} ieee_double_shape_type;

#define EXTRACT_WORDS(ix0,ix1,d)				\
do {								\
  ieee_double_shape_type ew_u;					\
  ew_u.value = (d);						\
  (ix0) = ew_u.parts.msw;					\
  (ix1) = ew_u.parts.lsw;					\
} while (0)

/* fdlibm's INSERT_WORDS writes each half through the shape union. The
 * game's code keeps both masks, so its compiler must have held them as
 * CONST_DOUBLEs, which combine leaves alone. This cc1 has a 64-bit
 * HOST_WIDE_INT, so combine tries
 * the high mask's load with `iw |= hi` and `iw &= msw_mask`, takes iw's known
 * bits from the insn before the earliest of the three, and deletes both masks
 * if that insn is `iw &= lsw_mask`. The union's bit-field stores always put it
 * there, so the stores are written out with both masks loaded first, which
 * moves the high mask's load ahead of `iw &= lsw_mask`.
 * `iw` is uninitialised like the union it stands for: each store keeps the
 * other half and both halves get written, so no unset bit reaches the result. */
typedef union {
    double value;
    unsigned long long word;
} ieee_double_word_type;

#define INSERT_WORDS(d,ix0,ix1)					\
do {								\
  ieee_double_word_type iw_u;					\
  unsigned long long iw, lo;					\
  unsigned long long hi = (unsigned long long)(u32)(ix0) << 32;	\
  unsigned long long lsw_mask = 0x00000000ffffffffULL;		\
  unsigned long long msw_mask = 0xffffffff00000000ULL;		\
  iw &= lsw_mask;						\
  iw |= hi;							\
  lo = (u32)(ix1);						\
  iw &= msw_mask;						\
  iw |= lo;							\
  iw_u.word = iw;						\
  (d) = iw_u.value;						\
} while (0)

static const double huge = 1.0e300;

/* Rounds a decimal number down to the nearest whole number. */
double floor(double x)
{
	s32 high_word,low_word,exponent;
	u32 fraction_mask,new_low_word;
	EXTRACT_WORDS(high_word,low_word,x);
	exponent = ((high_word>>20)&0x7ff)-0x3ff;
	if(exponent<20) {
	    if(exponent<0) { 	/* raise inexact if x != 0 */
		if(huge+x>0.0) {/* return 0*sign(x) if |x|<1 */
		    if(high_word>=0) {high_word=low_word=0;}
		    else if(((high_word&0x7fffffff)|low_word)!=0)
			{ high_word=0xbff00000;low_word=0;}
		}
	    } else {
		fraction_mask = (0x000fffff)>>exponent;
		if(((high_word&fraction_mask)|low_word)==0) return x; /* x is integral */
		if(huge+x>0.0) {	/* raise inexact flag */
		    if(high_word<0) high_word += (0x00100000)>>exponent;
		    high_word &= (~fraction_mask); low_word=0;
		}
	    }
	} else if (exponent>51) {
	    if(exponent==0x400) return x+x;	/* inf or NaN */
	    else return x;		/* x is integral */
	} else {
	    fraction_mask = ((u32)(0xffffffff))>>(exponent-20);
	    if((low_word&fraction_mask)==0) return x;	/* x is integral */
	    if(huge+x>0.0) { 		/* raise inexact flag */
		if(high_word<0) {
		    if(exponent==20) high_word+=1;
		    else {
			new_low_word = low_word+(1<<(52-exponent));
			if(new_low_word<low_word) high_word +=1 ; 	/* got a carry */
			low_word=new_low_word;
		    }
		}
		low_word &= (~fraction_mask);
	    }
	}
	INSERT_WORDS(x,high_word,low_word);
	return x;
}
