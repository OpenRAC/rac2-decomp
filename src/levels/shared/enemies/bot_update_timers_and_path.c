#include "common.h"
#include "structs/moby.h"
#include "pvars/bot.h"

extern int fast_dec_word_timer(void *);
extern void gfx_update_color_fade(void *, unsigned char *);
extern void moby_pulse_tint(unsigned char *);
extern void moby_update_eased_node(void *, void *, int, float, float);
extern int route_get_node_value(unsigned int, int);
extern unsigned char g_state_flag_b;

/* Per-frame update for a bot: ticks its timers, refreshes its path and aim, and picks its next waypoint. */
void bot_update_timers_and_path(Moby *object)
{
    BotVars *state = object->pvars;
    gfx_update_color_fade(object, &state->fade);
    if (object->state_time < 0xFFFF)
        ++object->state_time;
    fast_dec_word_timer(&state->timer_364);
    moby_pulse_tint(object);
    if (g_state_flag_b != 0 && object->state != 1)
        state->head_turn.scale = 1.75f;
    moby_update_eased_node(object, &state->head_turn, 1, 0.03f, 0.3f);
    moby_update_eased_node(object, &state->body_turn, 0, 0.03f, 0.3f);
    if (object->behavior != 7 && object->state != 1)
        state->move.area_path = route_get_node_value(state->route, state->route_start);
}
