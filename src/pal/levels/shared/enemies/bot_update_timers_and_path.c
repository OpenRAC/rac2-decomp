#include "include_asm.h"

#include "common.h"
extern int fast_dec_word_timer(void *);
extern void gfx_update_color_fade_pal(void *, unsigned char *);
extern void moby_pulse_tint_pal(unsigned char *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern int route_get_node_value(unsigned int, int);
extern unsigned char g_state_flag_b;

/* Per-frame update for a bot: ticks its timers, refreshes its path and aim, and picks its next waypoint. (PAL: 50 Hz easing rates) */
void bot_update_timers_and_path_pal(unsigned char *object)
{
    unsigned char *state = *(unsigned char **)(object + 0x68);
    gfx_update_color_fade_pal(object, state + 0x50);
    if (*(unsigned short *)(object + 0x96) < 0xFFFF)
        ++*(unsigned short *)(object + 0x96);
    fast_dec_word_timer(state + 0x364);
    moby_pulse_tint_pal(object);
    if (g_state_flag_b != 0 && object[0x20] != 1)
        *(float *)(state + 0x2B0) = 1.75f;
    moby_update_eased_node(object, state + 0x240, 1, 0.0432f, 0.43200004f);
    moby_update_eased_node(object, state + 0x2C0, 0, 0.0432f, 0.43200004f);
    if (object[0x95] != 7 && object[0x20] != 1)
        *(int *)(state + 0x14C) = route_get_node_value(*(unsigned int *)(state + 0x220), *(int *)(state + 0x368));
}
