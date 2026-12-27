#include "common.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "game/render.h"
#include "game/moby.h"
#include "globals/scene_playback_state.h"
#include "globals/moby_pool_start.h"
/* PlayBonusReelWithGameLoop_pal, the PAL copy of PlayBonusReelWithGameLoop: the same C, where rename cutscene_start_scripted becomes cutscene_start_scripted_pal; rename mc_update_state becomes mc_update_state_pal; rename pad_poll_ports becomes pad_poll_ports_pal; rename cutscene_update_scripted_actors becomes cutscene_update_scripted_actors_pal; rename RenderFrame becomes RenderFrame_pal; rename cutscene_end_scripted becomes cutscene_end_scripted_pal. */

extern MobyPoolStart *g_moby_pool_start MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state;
extern int g_current_game_mode;
extern int g_requested_game_mode;
extern int g_loaded_vu1_program __attribute__((sda));
extern int g_draw_enable_mask __attribute__((sda));
extern int g_play_frame_count;
extern int g_frame_counter_3_gp SDATA(D_001B1598);
extern int g_current_game_mode_gp SDATA(D_001A8BB0);

extern void cutscene_start_scripted_pal(void);
extern void mc_update_state_pal(void);
extern void pad_poll_ports_pal(void);
extern int cutscene_update_scripted_actors_pal(void);
extern void RenderFrame_pal(void);
extern int sceGsSyncV(int);
extern void cutscene_end_scripted_pal(void);

/* Plays a bonus reel scene: starts it, runs the frame loop while the scene is active, then ends it. Returns whether the player skipped it. */
int PlayBonusReelWithGameLoop_pal(int unused)
{
    MobyPoolStart *previous_entry;
    MobyPoolStart *entry;
    int i;
    int update_result;

    cutscene_start_scripted_pal();
    previous_entry = g_moby_pool_start;
    i = 0;
    if (i < g_scene_playback_state.count) {
        do {
            do {
                entry = g_scene_playback_state.objects[i];
                if (entry != 0 && previous_entry != entry) {
                    entry->previous = previous_entry;
                    previous_entry = entry;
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
        mc_update_state_pal();
        update_camera_view_matrices();
        update_moby_blend_slots();
        ResetGsRegisters();
        g_loaded_vu1_program = VU_PROGRAM_NONE;
        pad_poll_ports_pal();
        update_result = cutscene_update_scripted_actors_pal();
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_SKY | DRAW_MOBYS | DRAW_EFFECTS | DRAW_LETTERBOX;
        RenderFrame_pal();
        if (g_requested_game_mode != GAME_MODE_NONE) {
            g_current_game_mode = g_requested_game_mode;
            g_requested_game_mode = GAME_MODE_NONE;
        }
        VU1_syncChain(CHAIN_END);
        sceGsSyncV(0);
        g_frame_counter_3_gp = g_play_frame_count + 1;
    } while (g_current_game_mode == GAME_MODE_CUTSCENE);
    g_current_game_mode_gp = GAME_MODE_PLAY;
    cutscene_end_scripted_pal();
    return update_result;
}
