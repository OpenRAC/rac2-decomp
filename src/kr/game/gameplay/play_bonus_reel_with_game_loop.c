#include "common.h"
#include "structs/moby.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/save.h"
#include "game/movie.h"
#include "globals/scene_playback_state.h"
#include "globals/moby_pool_start.h"

extern void mc_update_state_kr(void);
extern int cutscene_update_scripted_actors_kr(void);
extern void RenderFrame_kr(void);

extern Moby *g_moby_pool_start MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state;
extern int g_current_game_mode;
extern int g_requested_game_mode;
extern int g_loaded_vu1_program __attribute__((sda));
extern int g_draw_enable_mask __attribute__((sda));
extern int g_play_frame_count;
extern int g_frame_counter_3_gp SDATA(D_001B1598);
extern int g_current_game_mode_gp SDATA(D_001A8BB0);

extern void cutscene_start_scripted(void);
extern int sceGsSyncV(int);

/* Links the queued scene entries' mobys to their predecessors, then runs its own game loop (mode
   2) with scripted actors until the game mode changes. Returns the last result of the actor
   update. */
int PlayBonusReelWithGameLoop_kr(int unused)
{
    Moby *previous;
    Moby *entry;
    int i;
    int update_result;

    cutscene_start_scripted();
    previous = g_moby_pool_start;
    i = 0;
    if (i < g_scene_playback_state.count) {
        do {
            do {
                entry = g_scene_playback_state.objects[i];
                if (entry != 0 && previous != entry) {
                    entry->next = previous;
                    previous = entry;
                }
            } while (0);
            i++;
        } while (i < g_scene_playback_state.count);
    }
    g_current_game_mode = GAME_MODE_CUTSCENE;
    do {
        VU1_sendChain();
        VU1_swapChain();
        PutDrawBufferSmall();
        gfx_queue_second_strip_packet();
        gfx_append_draw_list_header();
        mc_update_state_kr();
        update_camera_view_matrices();
        update_moby_blend_slots();
        ResetGsRegisters();
        g_loaded_vu1_program = VU_PROGRAM_NONE;
        pad_poll_ports();
        update_result = cutscene_update_scripted_actors_kr();
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_SKY | DRAW_MOBYS | DRAW_EFFECTS | DRAW_LETTERBOX;
        RenderFrame_kr();
        if (g_requested_game_mode != GAME_MODE_NONE) {
            g_current_game_mode = g_requested_game_mode;
            g_requested_game_mode = GAME_MODE_NONE;
        }
        VU1_syncChain(CHAIN_END);
        sceGsSyncV(0);
        g_frame_counter_3_gp = g_play_frame_count + 1;
    } while (g_current_game_mode == GAME_MODE_CUTSCENE);
    g_current_game_mode_gp = GAME_MODE_PLAY;
    cutscene_end_scripted();
    return update_result;
}
