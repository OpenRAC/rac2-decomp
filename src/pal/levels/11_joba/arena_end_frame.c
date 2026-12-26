#include "common.h"
#include "pvars/joba_arena.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/math.h"

extern u8 g_moby_l11_script_data_2[];
extern void menu_draw_top_panel_pal(void);
extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((section(".sdata")));
extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table;
extern u8 *g_arena_camera_table __attribute__((sda));

/* Ends the arena controller's frame: bumps its frame counter, runs the level script and a closing
   helper (PAL: 50 Hz timings). */
void arena_end_frame_pal(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    u16 *counter = (u16 *)&obj->state_time;
    if (*counter <= 0xFFFE) {
        *counter = *counter + 1;
    }
    fast_dec_word_timer(&state->action_delay);
    gfx_add_draw_callback_first(g_moby_l11_script_data_2, obj);
    menu_draw_top_panel_pal();
}
