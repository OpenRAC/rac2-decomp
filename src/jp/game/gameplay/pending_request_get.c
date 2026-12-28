#include "common.h"

extern int g_pending_request_flag_jp __attribute__((sda));

/* Returns whether a request was pending and clears the flag. */
int pending_request_take_jp(void) {
    int value = g_pending_request_flag_jp;

    g_pending_request_flag_jp = 0;
    return value != 0;
}
