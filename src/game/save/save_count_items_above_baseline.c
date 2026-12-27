#include "common.h"
#include "game/save.h"

/* A unit of its own so that the call to count_platinum_bolts goes through its symbol: USA v2.00 has has
   that function as assembly at an address of its own, and a call within one object can only
   reach the object's own copy. */


/* Counts how many more items than the saved starting amount are filled, keeping the result between 0 and 40. */
int count_free_platinum_bolts(void) {
    int count = count_platinum_bolts();
    int diff = count - count_spent_platinum_bolts();
    if (diff < 0) diff = 0;
    if (diff > 40) diff = 40;
    return diff;
}
