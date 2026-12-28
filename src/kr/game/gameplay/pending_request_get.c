#include "common.h"

extern int g_pending_request_flag_kr __attribute__((sda));

/* Returns the pending request flag. */
int pending_request_get_kr(void) {
    return g_pending_request_flag_kr;
}

/* Returns whether a request was pending and clears the flag. */
int pending_request_take_kr(void) {
    int value = g_pending_request_flag_kr;

    g_pending_request_flag_kr = 0;
    return value != 0;
}
