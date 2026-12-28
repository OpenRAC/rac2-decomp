#include "common.h"

extern int save_count_entries_above_threshold_kr(int index);

/* Sums the counts of every entry, and clamps the total to 0..40. */
int count_platinum_bolts_kr(void)
{
    int count = 0;
    int i;

    for (i = 0; i < 28; i++) {
        count += save_count_entries_above_threshold_kr(i);
    }
    if (count < 0) {
        count = 0;
    }
    if (count > 40) {
        count = 40;
    }
    return count;
}
