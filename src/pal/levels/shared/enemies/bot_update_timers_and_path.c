#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/bot.h"
extern int fast_dec_word_timer(void *);
extern void gfx_update_color_fade_pal(void *, unsigned char *);
extern void moby_pulse_tint_pal(unsigned char *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern int route_get_node_value(unsigned int, int);
extern unsigned char g_state_flag_b;

/* Per-frame update for a bot: ticks its timers, refreshes its path and aim, and picks its next waypoint. (PAL: 50 Hz easing rates) */
void bot_update_timers_and_path_pal(Moby *object)
{
    BotVars *state = object->pvars;
    gfx_update_color_fade_pal(object, &state->fade);
    if (object->state_time < 0xFFFF)
        ++object->state_time;
    fast_dec_word_timer(&state->timer_364);
    moby_pulse_tint_pal(object);
    if (g_state_flag_b != 0 && object->state != 1)
        state->head_turn.scale = 1.75f;
    moby_update_eased_node(object, &state->head_turn, 1, 0.0432f, 0.43200004f);
    moby_update_eased_node(object, &state->body_turn, 0, 0.0432f, 0.43200004f);
    if (object->behavior != 7 && object->state != 1)
        state->move.area_path = route_get_node_value(state->route, state->route_start);
}
