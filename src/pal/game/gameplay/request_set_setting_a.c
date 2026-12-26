#include "common.h"
#include "pal_frames.h"

/* request_set_setting_a_pal, the PAL copy of request_set_setting_a: the same C, where the value takes the 50 Hz scale. */


extern int g_requested_setting_a __attribute__((sda));

/* Stores the requested setting A, scaled to 50 Hz. */
void request_set_setting_a_pal(int value) {
    g_requested_setting_a = PAL_FRAMES(value);
}
