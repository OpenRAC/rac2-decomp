#include "common.h"

/* libgcc2.c, module L_umoddi3 -- GCC's runtime library. `symbol_addrs.txt` names
   0x001220F0 `__umoddi3`; the retail body is the whole `__udivmoddi4` inlined with
   `rp` = &w, 1344 bytes. Same source, compiler and provenance as its sibling
   src/core/libgcc/udivdi3.c (L_udivdi3) -- nothing is decompiled, because Sony shipped
   the object prebuilt and it is what retail linked; read that file's header for the
   full account of the revision, the driver and the two retail facts.

   What is specific to this module:

   - `addiu $sp,$sp,-0x30` in the prologue, before the delay slot -- 48 bytes, not
     the 0x10 of L_udivdi3, because `&w` is passed and `w` gets a stack slot.
     rac1-decomp measures 0x30 for its L_umoddi3 at 0x11F4F8 too and records that
     only Sony's own compiler emits it.
   - `__clz_tab` is this module's own copy of libgcc2.c's `static const` table, at
     0x0013AF58 -- 0x100 past L_udivdi3's, exactly as in rac1's retail (0x152D18
     against 0x152C18). Both addresses are readable from the two prologues' `lui
     $v0,0x14`: `addiu $v0,$v0,-0x50A8` here.
   - `daddu $t8,$sp,$zero` in the delay slot of the first `bnez` is `rp` = &w.
   - `__udivmoddi4` is `static inline` here too and the single call site inlines;
     the non-null `rp` keeps every `rr.s.low/high` store that the L_udivdi3 module
     folded away, which is where the 144-byte difference between the two comes from.

   GPL version 2-or-later with the libgcc linking exception; the copyright and
   permission notices are the ones reproduced in src/core/libgcc/fp_pack_float.c, and the
   text is in COPYING and THIRD_PARTY_NOTICES.md at the root. */

/* --- libgcc2.c's type vocabulary (unchanged) --------------------------------------- */

typedef unsigned int UQItype __attribute__((mode(QI)));
typedef int SItype __attribute__((mode(SI)));
typedef unsigned int USItype __attribute__((mode(SI)));
typedef int DItype __attribute__((mode(DI)));
typedef unsigned int UDItype __attribute__((mode(DI)));

/* Make sure that we don't accidentally use any normal C language built-in
   type names in the first part of this file.  Instead we want to use *only*
   the type names defined above.  The following macro definitions insure
   that if we *do* accidentally use some normal C language built-in type name,
   we will get a syntax error.  */

#define char     bogus_type
#define short    bogus_type
#define int      bogus_type
#define long     bogus_type
#define unsigned bogus_type
#define float    bogus_type
#define double   bogus_type

#define BITS_PER_UNIT 8

#define SI_TYPE_SIZE (sizeof(SItype) * BITS_PER_UNIT)

/* DIstructs are pairs of SItype values in the order determined by
   LIBGCC2_WORDS_BIG_ENDIAN, 0 for the EE.  */

struct DIstruct {
    SItype low, high;
};

/* We need this union to unpack/pack DImode values, since we don't have
   any arithmetic yet.  Incoming DImode parameters are stored into the
   `ll' field, and the unpacked result is read from the struct `s'.  */

typedef union {
    struct DIstruct s;
    DItype ll;
} DIunion;

/* --- longlong.h for __mips__ ------------------------------------------------------- */

#define __BITS4          (SI_TYPE_SIZE / 4)
#define __ll_B           (1L << (SI_TYPE_SIZE / 2))
#define __ll_lowpart(t)  ((USItype)(t) % __ll_B)
#define __ll_highpart(t) ((USItype)(t) / __ll_B)

#define umul_ppmm(w1, w0, u, v)                                                                    \
    __asm__("multu %2,%3"                                                                          \
            : "=l"((USItype)(w0)), "=h"((USItype)(w1))                                             \
            : "d"((USItype)(u)), "d"((USItype)(v)))
#define UMUL_TIME 10
#define UDIV_TIME 100

/* Define this unconditionally, so it can be used for debugging.  */
#define __udiv_qrnnd_c(q, r, n1, n0, d)                                                            \
    do {                                                                                           \
        USItype __d1, __d0, __q1, __q0;                                                            \
        USItype __r1, __r0, __m;                                                                   \
        __d1 = __ll_highpart(d);                                                                   \
        __d0 = __ll_lowpart(d);                                                                    \
                                                                                                   \
        __r1 = (n1) % __d1;                                                                        \
        __q1 = (n1) / __d1;                                                                        \
        __m = (USItype)__q1 * __d0;                                                                \
        __r1 = __r1 * __ll_B | __ll_highpart(n0);                                                  \
        if (__r1 < __m) {                                                                          \
            __q1--, __r1 += (d);                                                                   \
            if (__r1 >= (d)) /* i.e. we didn't get carry when adding to __r1 */                    \
                if (__r1 < __m)                                                                    \
                    __q1--, __r1 += (d);                                                           \
        }                                                                                          \
        __r1 -= __m;                                                                               \
                                                                                                   \
        __r0 = __r1 % __d1;                                                                        \
        __q0 = __r1 / __d1;                                                                        \
        __m = (USItype)__q0 * __d0;                                                                \
        __r0 = __r0 * __ll_B | __ll_lowpart(n0);                                                   \
        if (__r0 < __m) {                                                                          \
            __q0--, __r0 += (d);                                                                   \
            if (__r0 >= (d))                                                                       \
                if (__r0 < __m)                                                                    \
                    __q0--, __r0 += (d);                                                           \
        }                                                                                          \
        __r0 -= __m;                                                                               \
                                                                                                   \
        (q) = (USItype)__q1 * __ll_B | __q0;                                                       \
        (r) = __r0;                                                                                \
    } while (0)

/* The EE has no udiv_qrnnd instruction, so longlong.h falls back to the C
   expansion and asks for the normalization step.  */

#define UDIV_NEEDS_NORMALIZATION 1
#define udiv_qrnnd               __udiv_qrnnd_c

/* If we don't have count_leading_zeros, here is a default one.  The table is
   libgcc2.c's `static const UQItype __clz_tab[]`; this module's copy is the one
   at 0x0013AF58 in retail, referenced by address so this object holds no copy.  */

#define __clz_tab D_0013AF58

extern const UQItype g_clz_tab_b[];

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

#define add_ssaaaa(sh, sl, ah, al, bh, bl)                                                         \
    do {                                                                                           \
        USItype __x;                                                                               \
        __x = (al) + (bl);                                                                         \
        (sh) = (ah) + (bh) + (__x < (al));                                                         \
        (sl) = __x;                                                                                \
    } while (0)

#define sub_ddmmss(sh, sl, ah, al, bh, bl)                                                         \
    do {                                                                                           \
        USItype __x;                                                                               \
        __x = (al) - (bl);                                                                         \
        (sh) = (ah) - (bh) - (__x > (al));                                                         \
        (sl) = __x;                                                                                \
    } while (0)

/* --- libgcc2.c, the L_udivmoddi4 part (L_umoddi3 defines it too) ------------------ */

/* Divides one unsigned 64-bit number by another using 32-bit halves. Returns the quotient and,
   when remainder_out is not null, stores the remainder there; a zero divisor divides by zero on
   purpose. */
static inline UDItype __udivmoddi4(UDItype numerator, UDItype denominator, UDItype *remainder_out) {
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

    /* UDIV_NEEDS_NORMALIZATION is 1: the `!UDIV_NEEDS_NORMALIZATION' arm is not
       compiled.  Unlike the L_udivdi3 module, `rp' is not known to be null, so
       every remainder store below is live.  */

    if (den_high == 0) {
        if (den_low > num_high) {
            /* 0q = nn / 0D */

            count_leading_zeros(shift, den_low);

            if (shift != 0) {
                /* Normalize, i.e. make the most significant bit of the
                   denominator set.  */

                den_low = den_low << shift;
                num_high = (num_high << shift) | (num_low >> (SI_TYPE_SIZE - shift));
                num_low = num_low << shift;
            }

            udiv_qrnnd(quot_low, num_low, num_high, num_low, den_low);
            quot_high = 0;

            /* Remainder in n0 >> bm.  */
        } else {
            /* qq = NN / 0d */

            if (den_low == 0)
                den_low = 1 / den_low; /* Divide intentionally by zero.  */

            count_leading_zeros(shift, den_low);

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

                udiv_qrnnd(quot_high, num_high, num_top, num_high, den_low);
            }

            /* n1 != d0...  */

            udiv_qrnnd(quot_low, num_low, num_high, num_low, den_low);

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

            count_leading_zeros(shift, den_high);
            if (shift == 0) {
                /* From (n1 >= d1) /\ (the most significant bit of d1 is set),
                   conclude (the most significant bit of n1 is set) /\ (the
                   quotient digit q0 = 0 or 1).

                   This special case is necessary, not an optimization.  */

                /* The condition on the next line takes advantage of that
                   n1 >= d1 (true due to program flow).  */
                if (num_high > den_high || num_low >= den_low) {
                    quot_low = 1;
                    sub_ddmmss(num_high, num_low, num_high, num_low, den_high, den_low);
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

                udiv_qrnnd(quot_low, num_high, num_top, num_high, den_high);
                umul_ppmm(product_high, product_low, quot_low, den_low);

                if (product_high > num_high || (product_high == num_high && product_low > num_low)) {
                    quot_low--;
                    sub_ddmmss(product_high, product_low, product_high, product_low, den_high, den_low);
                }

                quot_high = 0;

                /* Remainder in (n1n0 - m1m0) >> bm.  */
                if (remainder_out != 0) {
                    sub_ddmmss(num_high, num_low, num_high, num_low, product_high, product_low);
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

/* --- libgcc2.c, the L_umoddi3 part (renamed: __umoddi3 is func_001220F0) ---------- */

UDItype __udivmoddi4();

/* Gives the remainder of dividing one unsigned 64-bit number by another. */
UDItype __umoddi3(UDItype u, UDItype v) {
    UDItype w;

    (void)__udivmoddi4(u, v, &w);

    return w;
}
