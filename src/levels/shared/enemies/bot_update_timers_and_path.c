#include "common.h"
#include "structs/moby.h"
#include "pvars/bot.h"
#include "game/math.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/moby.h"

extern unsigned char g_cheat_big_head_clank;

/* Per-frame update for a bot: ticks its timers, refreshes its path and aim, and picks its next waypoint. */
void bot_update_timers_and_path(Moby *object)
{
    BotVars *state = object->pvars;
    gfx_update_color_fade(object, &state->fade);
    if (object->state_time < 0xFFFF)
        ++object->state_time;
    fast_dec_word_timer(&state->timer_364);
    moby_pulse_tint(object);
    if (g_cheat_big_head_clank != 0 && object->state != BOT_WAITS_TO_BE_FOUND)
        state->head_turn.scale = 1.75f;
    joint_turn_update(object, &state->head_turn, 1, 0.03f, 0.3f);
    joint_turn_update(object, &state->body_turn, 0, 0.03f, 0.3f);
    if (object->behavior != BOT_FLIES && object->state != BOT_WAITS_TO_BE_FOUND)
        state->move.area_path = route_get_node_value(state->route, state->route_start);
}
