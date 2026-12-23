#include "include_asm.h"
#include "names.h"

/* libgcc single-precision software floating point, EE build - vendored copy.
 *
 * Modified distribution prepared by the RAC2 decompilation campaign on
 * 5 October 2026: upstream fp-bit.c was preprocessed for the EE single-float
 * configuration and one symbol was renamed. The original copyright,
 * GPL version 2-or-later notice, additional permissions, linking exception,
 * warranty disclaimer and author credits are retained below. Only
 * trailing whitespace on added comment lines is normalized.
 * See COPYING in this directory for the GNU GPL version 2 text. The root
 * MIT licence does not relicense this source or its generated copy within
 * candidates/boot.c.
 *
 * Provenance:
 *   upstream   rac1-decomp src/libgcc/fp-bit.c, commit
 *              cb22f0b0d3a171d1fd4b6851b86fe214a22c9822, sha256
 *              3069e3a1385e9b2d316929a676a71e2af8a834666b7388a89f10c52ae0e17336
 *   transform  one pass of the campaign's reconstructed 2.9-ee cpp:
 *              cpp -P -DFLOAT -DFLOAT_BIT_ORDER_MISMATCH -DNO_DENORMALS
 *                  -DUS_SOFTWARE_GOFAST
 *   rename     __unpack_f becomes func_00123400 at 16 occurrences in the
 *              preprocessed body. This is a mechanical, reversible rename;
 *              fptodp and every other body keep their original names.
 *
 * The published body is derived from the immutable two-symbol private trial;
 * it is independently qualified in the generated complete boot unit. The
 * refused fptodp body remains present and receives no matching credit.
 * The body between the markers is unchanged from the published PR13 source
 * at f39ac431876c1e05e88b9a2e28dce855a1e4f9cb. Only notices were restored.
 * See README.md in this directory and docs/RAC1-FP-BIT-EVIDENCE.md.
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

/* --- verbatim preprocessed fp-bit.c begins here --- */
 



























 






 






 


 
















































 

















 












typedef float SFtype __attribute__ ((mode (SF)));

 




typedef unsigned int UHItype __attribute__ ((mode (HI)));

typedef unsigned int USItype __attribute__ ((mode (SI)));

	typedef USItype fractype;

	typedef UHItype halffractype;

	typedef SFtype FLO_type;

 


 
 










 

typedef enum
{
  CLASS_SNAN,
  CLASS_QNAN,
  CLASS_ZERO,
  CLASS_NUMBER,
  CLASS_INFINITY
} fp_class_type;

typedef struct
{

  fp_class_type class;
  unsigned int sign;
  int normal_exp;


  union
    {
      fractype ll;
      halffractype l[2];
    } fraction;
} fp_number_type;

typedef union
{
  FLO_type value;
  fractype value_raw;




  struct
    {
      fractype fraction: 23  __attribute__ ((packed));
      unsigned int exp: 8  __attribute__ ((packed));
      unsigned int sign:1 __attribute__ ((packed));
    }
  bits;



}
FLO_union_type;

extern void math_unpack_float  (FLO_union_type *, fp_number_type *);

static __inline__ int fp_pack_isnan(fp_number_type *number) {
    return number->class == CLASS_SNAN || number->class == CLASS_QNAN;
}
static __inline__ int fp_pack_isinf(fp_number_type *number) {
    return number->class == CLASS_INFINITY;
}
static __inline__ int fp_pack_iszero(fp_number_type *number) {
    return number->class == CLASS_ZERO;
}

/* Single-precision packing from the GNU fp-bit.c implementation above. */
/* Packs the parts of a float back into a real float, with rounding. */
FLO_type fp_pack_float(fp_number_type *src) {
    FLO_union_type dst;
    fractype fraction = src->fraction.ll;
    int sign = src->sign;
    int exp = 0;

    if (fp_pack_isnan(src)) {
        exp = 255;
        fraction |= 0x100000;
    } else if (fp_pack_isinf(src)) {
        exp = 255;
        fraction = 0;
    } else if (fp_pack_iszero(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < -126) {
            int shift = -126 - src->normal_exp;
            exp = 0;
            if (shift > 25)
                fraction = 0;
            else
                fraction >>= shift;
            fraction >>= 7;
        } else if (src->normal_exp > 127) {
            exp = 255;
            fraction = 0;
        } else {
            exp = src->normal_exp + 127;
            if ((fraction & 127) == 64) {
                if (fraction & 128)
                    fraction += 64;
            } else {
                fraction += 63;
            }
            if (fraction >= ((fractype)1 << 31)) {
                fraction >>= 1;
                exp += 1;
            }
            fraction >>= 7;
        }
    }
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
    return dst.value;
}

/* Takes a float apart into its sign, kind, exponent and fraction. */
void
func_00123400  (FLO_union_type * src, fp_number_type * dst)
{
   


  fractype fraction;
  int exp;
  int sign;


  

  fraction = src->bits.fraction;
  exp = src->bits.exp;
  sign = src->bits.sign;


  dst->sign = sign;
  if (exp == 0)
    {
       
       



      if (fraction == 0

	  || 1

	  )
	{
	   
	  dst->class = CLASS_ZERO;
	}
      else
	{
	   


	  dst->normal_exp = exp - 127  + 1;
	  fraction <<= 7L ;

	  dst->class = CLASS_NUMBER;

	  while (fraction < (1LL<<(23 + 7L )) )
	    {
	      fraction <<= 1;
	      dst->normal_exp--;
	    }

	  dst->fraction.ll = fraction;
	}
    }
  else if (exp == (0xff) )
    {
       
      if (fraction == 0)
	{
	   
	  dst->class = CLASS_INFINITY;
	}
      else
	{
	   
	  if (fraction & 0x100000L )
	    {
	      dst->class = CLASS_QNAN;
	    }
	  else
	    {
	      dst->class = CLASS_SNAN;
	    }
	   
	  dst->fraction.ll = fraction;
	}
    }
  else
    {
       
      dst->normal_exp = exp - 127 ;
      dst->class = CLASS_NUMBER;
      dst->fraction.ll = (fraction << 7L ) | (1LL<<(23 + 7L )) ;
    }
}

extern FLO_type fp_pack_float(fp_number_type *);

/* Builds a float from a kind, sign, exponent and fraction. */
FLO_type fp_build_float_from_parts(fp_class_type classification, unsigned int sign, int exponent, fractype fraction) {
    fp_number_type number;
    number.class = classification;
    number.sign = sign;
    number.normal_exp = exponent;
    number.fraction.ll = fraction;
    return fp_pack_float(&number);
}

extern double fp_build_double_from_parts(fp_class_type, unsigned int, int, unsigned long);

/* Converts a float to a double using software math. */
double __extendsfdf2(FLO_type value) {
    fp_number_type number;
    FLO_type input = value;
    math_unpack_float((FLO_union_type *)&input, &number);
    return fp_build_double_from_parts(number.class, number.sign, number.normal_exp,
                         (unsigned long)number.fraction.ll << 30);
}

/* Reads an unsigned LEB128 value into output and returns the next byte in the exception data
   stream. */
unsigned char *eh_read_uleb128(unsigned char *stream, unsigned int *output)
{
  unsigned char byte;
  unsigned int result;
  unsigned int shift;

  byte = *stream++;
  result = byte & 0x7f;
  shift = 0;

  while ((byte & 0x80) != 0) {
    byte = *stream++;
    shift += 7;
    result |= (byte & 0x7f) << shift;
  }

  *output = result;
  return stream;
}

/* Reads a signed LEB128 value into output and returns the next byte in the exception data
   stream. */
unsigned char *eh_read_sleb128(unsigned char *stream, int *output) {
    unsigned int shift = 0;
    int value = 0;
    unsigned int byte;
    do {
        byte = *stream++;
        value |= (byte & 0x7F) << shift;
        shift += 7;
    } while (byte & 0x80);
    if (shift < 32 && (byte & 0x40))
        value |= -1 << shift;
    *output = value;
    return stream;
}


typedef struct {
    int **records;
    int count;
} RecordOutput;

/* Collects the usable records of one chain into a list and tracks the lowest and highest address they cover. */
void eh_collect_fde_records(int *record, RecordOutput *output, unsigned int *minimum, unsigned int *maximum) {
    unsigned int low = *minimum;
    unsigned int high = *maximum;
    RecordOutput *destination = output;
    if (record[0] != 0) {
        do {
            if (record[1] != 0 && record[2] != 0) {
                unsigned int address;
                unsigned int end;
                destination->records[destination->count++] = record;
                address = record[2];
                end = address + record[3];
                if (address < low)
                    low = address;
                if (high < end)
                    high = end;
            }
            record = (int *)((char *)record + record[0] + 4);
        } while (record[0] != 0);
    }
    *minimum = low;
    *maximum = high;
}


/* libgcc.a frame.o: find_fde, verbatim from the gcc/frame.c of
   gnu-ee-binutils-gcc-1.1 with gthr-single.h's object mutex. The inline
   __gthread_mutex_lock/unlock calls return 0 and leave no code, but the
   unlock's inline body ends a block between the object walk and the
   `ob == 0` test: jump threading sends the walk's initial null exit
   straight to `return 0` while the break path keeps the test, as in
   retail. Without them both exits share the test and it is deleted. */

struct dwarf_fde {
    unsigned int length;
    int CIE_delta;
    void *pc_begin;
    unsigned int pc_range;
};

typedef struct dwarf_fde fde;

struct object {
    void *pc_begin;
    void *pc_end;
    struct dwarf_fde *fde_begin;
    struct dwarf_fde **fde_array;
    unsigned int count;
    struct object *next;
};

typedef int __gthread_mutex_t;

static __inline__ int __gthread_mutex_lock(__gthread_mutex_t *mutex __attribute__ ((__unused__))) {
    return 0;
}

static __inline__ int __gthread_mutex_unlock(__gthread_mutex_t *mutex __attribute__ ((__unused__))) {
    return 0;
}

static __gthread_mutex_t object_mutex = 0;

extern struct object *g_registered_frame_objects;
extern void eh_init_object(struct object *);

/* Finds the exception frame record that covers a given code address. */
fde *find_fde(void *pc) {
    struct object *frame_object;
    unsigned int lo, hi;

    __gthread_mutex_lock(&object_mutex);

    for (frame_object = g_registered_frame_objects; frame_object; frame_object = frame_object->next) {
        if (frame_object->pc_begin == 0)
            eh_init_object(frame_object);
        if (pc >= frame_object->pc_begin && pc < frame_object->pc_end)
            break;
    }

    __gthread_mutex_unlock(&object_mutex);

    if (frame_object == 0)
        return 0;

    /* Standard binary search algorithm.  */
    for (lo = 0, hi = frame_object->count; lo < hi;) {
        unsigned int i = (lo + hi) / 2;
        fde *record = frame_object->fde_array[i];

        if (pc < record->pc_begin)
            hi = i;
        else if (pc >= record->pc_begin + record->pc_range)
            lo = i + 1;
        else
            return record;
    }

    return 0;
}

/* libgcc.a frame.o: extract_cie_info, verbatim from the gcc/frame.c of
   gnu-ee-binutils-gcc-1.1 - the same public source the qualified compiler is
   built from. The CIE is reached back through f->CIE_delta, and the unaligned
   pointer read is read_pointer's packed union, which is why retail shows an
   lwl/lwr pair rather than a plain lw. */

struct dwarf_cie {
    unsigned int length;
    int CIE_id;
    unsigned char version;
    char augmentation[1];
};

struct cie_info {
    char *augmentation;
    void *eh_ptr;
    int code_align;
    int data_align;
    unsigned int ra_regno;
};

union unaligned {
    unsigned int b2 __attribute__ ((mode (HI)));
    void *p;
    unsigned int b4 __attribute__ ((mode (SI)));
} __attribute__ ((packed));

static __inline__ void *read_pointer(void *p) {
    union unaligned *up = p;
    return up->p;
}

static __inline__ struct dwarf_cie *get_cie(fde *f) {
    return (struct dwarf_cie *)((void *)&f->CIE_delta - f->CIE_delta);
}

extern int func_00115544(const char *, const char *);
extern unsigned int func_001157AC(const char *);


static __inline__ unsigned int read_1byte(void *p) { return *(unsigned char *)p; }
static __inline__ unsigned int read_2byte(void *p) { return ((union unaligned *)p)->b2; }
static __inline__ unsigned int read_4byte(void *p) { return ((union unaligned *)p)->b4; }

/* Public libgcc frame.c: DWARF call-frame instruction interpreter. */
#define FIRST_PSEUDO_REGISTER 79

typedef struct frame_state
{
  void *cfa;
  void *eh_ptr;
  long cfa_offset;
  long args_size;
  long reg_or_offset[FIRST_PSEUDO_REGISTER+1];
  unsigned short cfa_reg;
  unsigned short retaddr_column;
  char saved[FIRST_PSEUDO_REGISTER+1];
} frame_state;

#define REG_UNSAVED 0
#define REG_SAVED_OFFSET 1
#define REG_SAVED_REG 2

/* The current unwind state, plus a saved copy for DW_CFA_remember_state.  */

struct frame_state_internal
{
  struct frame_state s;
  struct frame_state_internal *saved_state;
};

#define DW_CFA_advance_loc	0x40
#define DW_CFA_offset		0x80
#define DW_CFA_restore		0xc0
#define DW_CFA_nop		0x00
#define DW_CFA_set_loc		0x01
#define DW_CFA_advance_loc1	0x02
#define DW_CFA_advance_loc2	0x03
#define DW_CFA_advance_loc4	0x04
#define DW_CFA_offset_extended	0x05
#define DW_CFA_restore_extended	0x06
#define DW_CFA_undefined	0x07
#define DW_CFA_same_value	0x08
#define DW_CFA_register		0x09
#define DW_CFA_remember_state	0x0a
#define DW_CFA_restore_state	0x0b
#define DW_CFA_def_cfa		0x0c
#define DW_CFA_def_cfa_register	0x0d
#define DW_CFA_def_cfa_offset	0x0e
#define DW_CFA_GNU_window_save	0x2d
#define DW_CFA_GNU_args_size	0x2e

extern void *malloc(unsigned int);
extern void func_00115F78(void *);
extern void func_00115E28(void);

/* Runs one unwind instruction and updates the saved register state. */
void *
func_00123D30 (void *cursor, struct frame_state_internal *state,
	       struct cie_info *info, void **pc)
{
  unsigned opcode = *(unsigned char *)cursor++;
  unsigned reg;
  int offset;

  if (opcode & DW_CFA_advance_loc)
    *pc += ((opcode & 0x3f) * info->code_align);
  else if (opcode & DW_CFA_offset)
    {
      reg = (opcode & 0x3f);
      cursor = eh_read_uleb128 (cursor, (unsigned int *)&offset);
      offset *= info->data_align;
      state->s.saved[reg] = REG_SAVED_OFFSET;
      state->s.reg_or_offset[reg] = offset;
    }
  else if (opcode & DW_CFA_restore)
    {
      reg = (opcode & 0x3f);
      state->s.saved[reg] = REG_UNSAVED;
    }
  else switch (opcode)
    {
    case DW_CFA_set_loc:
      *pc = read_pointer (cursor);
      cursor += sizeof (void *);
      break;
    case DW_CFA_advance_loc1:
      *pc += read_1byte (cursor);
      cursor += 1;
      break;
    case DW_CFA_advance_loc2:
      *pc += read_2byte (cursor);
      cursor += 2;
      break;
    case DW_CFA_advance_loc4:
      *pc += read_4byte (cursor);
      cursor += 4;
      break;

    case DW_CFA_offset_extended:
      cursor = eh_read_uleb128 (cursor, &reg);
      cursor = eh_read_uleb128 (cursor, (unsigned int *)&offset);
      offset *= info->data_align;
      state->s.saved[reg] = REG_SAVED_OFFSET;
      state->s.reg_or_offset[reg] = offset;
      break;
    case DW_CFA_restore_extended:
      cursor = eh_read_uleb128 (cursor, &reg);
      state->s.saved[reg] = REG_UNSAVED;
      break;

    case DW_CFA_undefined:
    case DW_CFA_same_value:
    case DW_CFA_nop:
      break;

    case DW_CFA_register:
      {
	unsigned source_reg;
	cursor = eh_read_uleb128 (cursor, &reg);
	cursor = eh_read_uleb128 (cursor, &source_reg);
	state->s.saved[reg] = REG_SAVED_REG;
	state->s.reg_or_offset[reg] = source_reg;
      }
      break;

    case DW_CFA_def_cfa:
      cursor = eh_read_uleb128 (cursor, &reg);
      cursor = eh_read_uleb128 (cursor, (unsigned int *)&offset);
      state->s.cfa_reg = reg;
      state->s.cfa_offset = offset;
      break;
    case DW_CFA_def_cfa_register:
      cursor = eh_read_uleb128 (cursor, &reg);
      state->s.cfa_reg = reg;
      break;
    case DW_CFA_def_cfa_offset:
      cursor = eh_read_uleb128 (cursor, (unsigned int *)&offset);
      state->s.cfa_offset = offset;
      break;

    case DW_CFA_remember_state:
      {
	struct frame_state_internal *save =
	  (struct frame_state_internal *)
	  malloc (sizeof (struct frame_state_internal));
	memcpy (save, state, sizeof (struct frame_state_internal));
	state->saved_state = save;
      }
      break;
    case DW_CFA_restore_state:
      {
	struct frame_state_internal *save = state->saved_state;
	memcpy (state, save, sizeof (struct frame_state_internal));
	func_00115F78 (save);
      }
      break;

      /* FIXME: Hardcoded for SPARC register window configuration.  */
    case DW_CFA_GNU_window_save:
      for (reg = 16; reg < 32; ++reg)
	{
	  state->s.saved[reg] = REG_SAVED_OFFSET;
	  state->s.reg_or_offset[reg] = (reg - 16) * sizeof (void *);
	}
      break;

    case DW_CFA_GNU_args_size:
      cursor = eh_read_uleb128 (cursor, (unsigned int *)&offset);
      state->s.args_size = offset;
      break;

    default:
      func_00115E28 ();
    }
  return cursor;
}


extern fde *find_fde(void *);
extern void *eh_extract_cie_info(fde *, struct cie_info *);
extern void *memset(void *, int, unsigned int);

/* Reconstruct the DWARF frame state for the instruction at pc. */
/* Works out how the stack frame is laid out at a given code address, for exception handling. */
frame_state *__frame_state_for(void *pc, frame_state *state) {
    fde *record;
    struct cie_info cie;
    struct frame_state_internal unwind_state;
    void *insn, *end, *location;
    unsigned int augmentation_length;
    record = find_fde(pc);
    if (record == 0) return 0;
    insn = eh_extract_cie_info(record, &cie);
    if (insn == 0) return 0;
    memset(&unwind_state, 0, sizeof(unwind_state));
    unwind_state.s.retaddr_column = cie.ra_regno;
    unwind_state.s.eh_ptr = cie.eh_ptr;
    end = (void *)get_cie(record) + get_cie(record)->length + 4;
    while (insn < end)
        insn = unwind_execute_cfa_instruction(insn, &unwind_state, &cie, 0);
    insn = record + 1;
    if (cie.augmentation[0] == 'z') {
        insn = eh_read_uleb128(insn, &augmentation_length);
        insn += augmentation_length;
    }
    end = (void *)record + record->length + 4;
    location = record->pc_begin;
    while (insn < end && location <= pc)
        insn = unwind_execute_cfa_instruction(insn, &unwind_state, &cie, &location);
    *state = unwind_state.s;
    return state;
}

ASM_FUNC("asm/core", func_00124414);

ASM_FUNC("asm/core", func_001244B8);

ASM_FUNC("asm/core", func_00124540);
