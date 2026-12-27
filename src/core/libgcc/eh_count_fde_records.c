#include "common.h"
#include "structs.h"

/* Counts how many records in a chain are usable. */
int eh_count_fde_records(int *record) {
    int count = 0;
    if (record[0] != 0) {
        do {
            if (record[1] != 0 && record[2] != 0) {
                count++;
            }
            record = (int *)((char *)record + record[0] + 4);
        } while (record[0] != 0);
    }
    return count;
}
