#include "common.h"

extern int g_pending_request_flag_jp __attribute__((sda));

/* Returns the pending request flag. */
int pending_request_get_jp(void) {
    return g_pending_request_flag_jp;
}
