#ifndef STRUCTS_MOBY_POOL_LISTS_H
#define STRUCTS_MOBY_POOL_LISTS_H

#include "common.h"

/* The lists that a search for mobys fills. */

/* The 64-entry table of the family above: two rows of 64 words, eight more words, and
   three counters.  (The same table is indexed as words by slot_list_add: 0x88 -> 0x220,
   0x89 -> 0x224.) */
typedef struct {
    int row0[64];
    int row1[64];
    int row2[8];
    int count;
    int flag;
    int limit;
} NearestMobyList;

#endif
