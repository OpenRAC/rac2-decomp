#include "common.h"
#include "pvars/joba_arena.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern u8 g_moby_l11_script_data_2[];
extern void func_300150(void *);
extern void func_2F8AD0(void *, void *);
extern void func_31F338(void);
extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((section(".sdata")));
extern u8 *g_group_id_lists[];
extern u8 *g_moby_l11_table;
extern u8 *g_arena_camera_table __attribute__((sda));
extern MusicStreamState g_music_state;

/* Ends the arena controller's frame: bumps its frame counter, runs the level script and a closing
   helper (PAL: 50 Hz timings). */
void arena_end_frame_pal(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    u16 *counter = (u16 *)&obj->state_time;
    if (*counter <= 0xFFFE) {
        *counter = *counter + 1;
    }
    func_300150(&state->action_delay);
    func_2F8AD0(g_moby_l11_script_data_2, obj);
    func_31F338();
}

