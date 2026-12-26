#include "common.h"
#include "pvars/maktar_nebula_arena.h"
#include "structs/moby.h"


extern int fast_dec_word_timer(void *);
extern void gfx_add_draw_callback_third(char *, char *);
extern void module_l00_call_handler_2(void);
extern char g_stage_draw_callback[];
extern u8 g_game_flag_table[];

/* Ticks the arena controller's frame counter and timer and, once it is past state 1, registers the stage draw callback (PAL). */
void arena_tick_controller_pal(char *moby) {
    Moby *self = moby;
    MaktarNebulaArenaVars *vars = self->pvars;
    u16 timer = self->state_time;

    if (timer <= 0xFFFE)
        self->state_time = timer + 1;
    fast_dec_word_timer(&vars->action_delay);
    if (self->state > 1)
        gfx_add_draw_callback_third(g_stage_draw_callback, self);
    module_l00_call_handler_2();
}

