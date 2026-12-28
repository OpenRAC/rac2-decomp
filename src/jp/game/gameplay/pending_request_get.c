#include "common.h"

extern int ref_JP_0029CFA8_00 __attribute__((sda));

/* Returns whether a request was pending and clears the flag. */
int pending_request_take_jp(void) {
    int value = ref_JP_0029CFA8_00;

    ref_JP_0029CFA8_00 = 0;
    return value != 0;
}
