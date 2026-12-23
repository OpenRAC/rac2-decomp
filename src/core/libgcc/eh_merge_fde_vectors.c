#include "common.h"

/* libgcc frame.c: fde_merge (GPL version 2-or-later with the libgcc linking
   exception; the same public source the qualified compiler is built from,
   gnu-ee-binutils-gcc-1.1, gcc/frame.c). Merge the two sorted FDE vectors V1
   and V2, leaving the result in V1. fde_compare is the file's static inline,
   (saddr) x->pc_begin - (saddr) y->pc_begin. */

typedef struct
{
  u32 length;
  s32 CIE_delta;
  void *pc_begin;
  u32 pc_range;
} fde;

typedef struct
{
  fde **array;
  u32 count;
} fde_vector;

/* Returns the difference between the start addresses of two frame records: positive when the
   first one starts later. */
static __inline__ int fde_compare(fde *first, fde *second) {
    return (int)first->pc_begin - (int)second->pc_begin;
}

/* Merges two sorted lists of frame records into the first list. */
void eh_merge_fde_vectors(fde_vector *merged, const fde_vector *incoming) {
    u32 merged_left, incoming_left;
    fde *record;

    incoming_left = incoming->count;
    if (incoming_left > 0) {
        merged_left = merged->count;
        do {
            incoming_left--;
            record = incoming->array[incoming_left];
            while (merged_left > 0 && fde_compare(merged->array[merged_left - 1], record) > 0) {
                merged->array[merged_left + incoming_left] = merged->array[merged_left - 1];
                merged_left--;
            }
            merged->array[merged_left + incoming_left] = record;
        } while (incoming_left > 0);
        merged->count += incoming->count;
    }
}
