#include "common.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/render.h"
#include "game/gameplay.h"

extern char g_stage_draw_callback[];

/* Ticks the arena controller's frame counter and timer and, once it is past state 1, registers the stage draw callback (PAL). */
void arena_tick_controller_pal(char *actor) {
    Moby *actorAlias = actor;
    MaktarNebulaArenaVars *vars = actorAlias->pvars;
    u16 timer = actorAlias->state_time;

    if (timer <= 0xFFFE)
        actorAlias->state_time = timer + 1;
    fast_dec_word_timer(&vars->action_delay);
    if (actorAlias->state > 1)
        gfx_add_draw_callback_third(g_stage_draw_callback, actorAlias);
    ui_draw_help_box_l00();
}
