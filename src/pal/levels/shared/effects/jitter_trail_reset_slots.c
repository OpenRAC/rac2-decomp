#include "common.h"
#include "pal_frames.h"

extern short g_jitter_trail_timers[];
extern short g_jitter_trail_counts[];
extern short g_jitter_trail_flags[];
extern int g_jitter_trail_param_a __attribute__((nosda));
extern int g_jitter_trail_param_b __attribute__((sda));
extern int g_jitter_trail_reset_value_a __attribute__((sda));
extern int g_jitter_trail_reset_value_b __attribute__((sda));
extern float g_jitter_trail_alpha_scale __attribute__((nosda));

/* jitter_trail_reset_slots_pal, the PAL copy of jitter_trail_reset_slots: the same C, with both latches scaled to 50 Hz. */
/* Resets the four jitter trail slots and restarts the two latches. (PAL: 50 Hz timings) */
void jitter_trail_reset_slots_pal(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        g_jitter_trail_timers[i] = 2;
        g_jitter_trail_counts[i] = 2;
        g_jitter_trail_flags[i] = 1;
    }
    g_jitter_trail_param_a = PAL_FRAMES(g_jitter_trail_reset_value_a);
    g_jitter_trail_param_b = PAL_FRAMES(g_jitter_trail_reset_value_b);
    g_jitter_trail_alpha_scale = 1.0f;
}
