#include "common.h"

/* libgcc2.c, module L_udivdi3 -- GCC's runtime library. `symbol_addrs.txt` names
   0x00121B20 `__udivdi3`; the retail body is the whole `__udivmoddi4` inlined with
   the constant `rp` = 0 folded away, 1488 bytes. The text below is the active part
   of libgcc2.c plus the longlong.h macros that libgcc2.c includes for it; nothing
   is decompiled, because Sony shipped the object prebuilt and it is what retail
   linked.

   Provenance: libgcc2.c and longlong.h from GCC trunk at revision 31cf01446d
   (1999-09-09), the revision rac1-decomp pinned for its own libgcc, unchanged
   apart from the removal of the `#ifdef L_*` gates and the renames marked below.
   Built with the SDK's unmodified Sony EE-GCC 2.9-ee-991111-01 through its xgcc
   driver (config/cflags.txt "sdk -O2 -G2 -ffunction-sections"), which is the
   compiler that produced Sony's object: the driver is what sets `__mips__`, and
   longlong.h picks its MIPS `umul_ppmm` from it. cc1 must not be called directly
   for this module (see rac1-decomp src/libgcc/README.md).

   Two facts this file encodes, both read from the retail bytes:

   - `addiu $sp,$sp,-0x10` in the prologue, in the delay slot of the `bnez`: the
     frame Sony's build reserves and no instruction touches. rac1-decomp measures
     the same 0x10 for its L_udivdi3 at 0x11EF28 and records that only Sony's own
     compiler emits it.
   - `__clz_tab` sits at 0x0013AE58 (the `lui $v0,0x14` / `addiu $v0,$v0,-0x51A8`
     pair at +96): libgcc2.c declares the 256-byte table `static const` in this
     module, so L_umoddi3's own copy lands 0x100 later at 0x0013AF58. It is named
     by address here -- the campaign's `D_XXXXXXXX` convention -- so the bytes keep
     their place in the boot's data blob instead of being emitted a second time in
     this object.

   `__udivmoddi4` is `static inline` for this module: libgcc2.c's
   `#define L_udivmoddi4` fires for L_udivdi3 as well, and the single call site
   inlines. `count_leading_zeros` is longlong.h's fallback (the R5900 has no
   `clz`), which is what makes `__clz_tab` reachable at all.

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
   libgcc2.c's `static const UQItype __clz_tab[]`, at 0x0013AE58 in retail; it is
   referenced by address so this object holds no copy of it.  The macro body is
   longlong.h's, with the table substituted for its `extern` declaration.  */

#define __clz_tab D_0013AE58

extern const UQItype g_clz_tab_a[];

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

/* --- libgcc2.c, the L_udivmoddi4 part (L_udivdi3 defines it too) ------------------- */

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
       compiled, which is why retail's first `count_leading_zeros' is reachable
       straight from the `d1 == 0' test.  */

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

/* --- libgcc2.c, the L_udivdi3 part (renamed: __udivdi3 is func_00121B20) ---------- */

/* Divides one unsigned 64-bit number by another and gives the quotient. */
UDItype __udivdi3(UDItype n, UDItype d) {
    return __udivmoddi4(n, d, (UDItype *)0);
}
