#include "common.h"
/* libgcc frame.o: end_fde_sort (with frame_heapsort inlined), from GCC's frame.c,
   carried from rac3-decomp's src/boot_elf/core/libgcc/frame.c (func_00129BF0), the
   same instructions there. abort is func_00115E28, free func_00115F78, fde_split
   func_001242A0 and fde_merge func_001235C8; abort is noreturn, as
   frame.c's stdlib.h declares it. GPL-2.0-or-later with the libgcc linking
   exception below. No proprietary SDK source is used. */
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

typedef unsigned int size_t;

typedef          int  sword __attribute__ ((mode (SI)));
typedef unsigned int  uword __attribute__ ((mode (SI)));
typedef unsigned int  uaddr __attribute__ ((mode (pointer)));
typedef          int  saddr __attribute__ ((mode (pointer)));

#define abort func_00115E28
#define free func_00115F78
#define fde_split eh_split_fde_vector
#define fde_merge eh_merge_fde_vectors

extern void abort (void) __attribute__ ((__noreturn__));
extern void free (void *);

/* The first few fields of an FDE.  */

struct dwarf_fde {
  uword length;
  sword CIE_delta;
  void* pc_begin;
  uaddr pc_range;
} __attribute__ ((packed, aligned (__alignof__ (void *))));

typedef struct dwarf_fde fde;

/* Ordering function for FDEs.  Functions can't overlap, so we just compare
   their starting addresses.  */

static inline saddr
fde_compare (fde *first, fde *second)
{
  return (saddr)first->pc_begin - (saddr)second->pc_begin;
}

typedef struct fde_vector
{
  fde **array;
  size_t count;
} fde_vector;

typedef struct fde_accumulator
{
  fde_vector linear;
  fde_vector erratic;
} fde_accumulator;

extern void fde_split (fde_vector *linear, fde_vector *erratic);
extern void fde_merge (fde_vector *v1, const fde_vector *v2);

/* This is O(n log(n)).  BSD/OS defines heapsort in stdlib.h, so we must
   use a name that does not conflict.  */
static inline void
frame_heapsort (fde_vector *erratic)
{
  /* For a description of this algorithm, see:
     Samuel P. Harbison, Guy L. Steele Jr.: C, a reference manual, 2nd ed.,
     p. 60-61. */
  fde ** heap = erratic->array;
  /* A portion of the array is called a "heap" if for all i>=0:
     If i and 2i+1 are valid indices, then a[i] >= a[2i+1].
     If i and 2i+2 are valid indices, then a[i] >= a[2i+2]. */
#define SWAP(x,y) do { fde * tmp = x; x = y; y = tmp; } while (0)
  size_t heap_size = erratic->count;
  size_t heap_start = heap_size;
  size_t i;

  while (heap_start > 0)
    {
      /* Invariant: a[m..n-1] is a heap. */
      heap_start--;
      for (i = heap_start; 2*i+1 < heap_size; )
        {
          if (2*i+2 < heap_size
              && fde_compare (heap[2*i+2], heap[2*i+1]) > 0
              && fde_compare (heap[2*i+2], heap[i]) > 0)
            {
              SWAP (heap[i], heap[2*i+2]);
              i = 2*i+2;
            }
          else if (fde_compare (heap[2*i+1], heap[i]) > 0)
            {
              SWAP (heap[i], heap[2*i+1]);
              i = 2*i+1;
            }
          else
            break;
        }
    }
  while (heap_size > 1)
    {
      /* Invariant: a[0..n-1] is a heap. */
      heap_size--;
      SWAP (heap[0], heap[heap_size]);
      for (i = 0; 2*i+1 < heap_size; )
        {
          if (2*i+2 < heap_size
              && fde_compare (heap[2*i+2], heap[2*i+1]) > 0
              && fde_compare (heap[2*i+2], heap[i]) > 0)
            {
              SWAP (heap[i], heap[2*i+2]);
              i = 2*i+2;
            }
          else if (fde_compare (heap[2*i+1], heap[i]) > 0)
            {
              SWAP (heap[i], heap[2*i+1]);
              i = 2*i+1;
            }
          else
            break;
        }
    }
#undef SWAP
}

/* end_fde_sort */
/* Sorts all frame records by address and gives back the sorted list. */
fde ** eh_sort_fde_vector (fde_accumulator *accumulator, size_t count)
{
  if (accumulator->linear.count != count)
    abort ();
  fde_split (&accumulator->linear, &accumulator->erratic);
  if (accumulator->linear.count + accumulator->erratic.count != count)
    abort ();
  frame_heapsort (&accumulator->erratic);
  fde_merge (&accumulator->linear, &accumulator->erratic);
  free (accumulator->erratic.array);
  return accumulator->linear.array;
}
