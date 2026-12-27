#include "names.h"
/* PlayBonusReelWithGameLoop_us2, the USA v2.00 copy of PlayBonusReelWithGameLoop: the same C, where rename mc_update_state becomes mc_update_state_us2; rename cutscene_update_scripted_actors becomes cutscene_update_scripted_actors_us2; rename RenderFrame becomes RenderFrame_us2. */
#include "common.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/movie.h"
#include "globals/scene_playback_state.h"
#include "globals/moby_pool_start.h"

extern MobyPoolStart *g_moby_pool_start MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state;
extern int g_current_game_mode;
extern int g_requested_game_mode;
extern int g_loaded_vu1_program __attribute__((sda));
extern int g_draw_enable_mask __attribute__((sda));
extern int g_play_frame_count;
extern int g_frame_counter_3_gp SDATA(D_001B1598);
extern int g_current_game_mode_gp SDATA(D_001A8BB0);

extern void cutscene_start_scripted(void);
extern void mc_update_state_us2(void);
extern int cutscene_update_scripted_actors_us2(void);
extern void RenderFrame_us2(void);
extern int sceGsSyncV(int);

/* Plays the bonus reel while the game loop keeps running (USA v2.00). */
int PlayBonusReelWithGameLoop_us2(int unused)
{
    MobyPoolStart *prev;
    MobyPoolStart *entry;
    int i;
    int update_result;

    cutscene_start_scripted();
    prev = g_moby_pool_start;
    i = 0;
    if (i < g_scene_playback_state.count) {
        do {
            do {
                entry = g_scene_playback_state.objects[i];
                if (entry != 0 && prev != entry) {
                    entry->previous = prev;
                    prev = entry;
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
        mc_update_state_us2();
        update_camera_view_matrices();
        update_moby_blend_slots();
        ResetGsRegisters();
        g_loaded_vu1_program = VU_PROGRAM_NONE;
        pad_poll_ports();
        update_result = cutscene_update_scripted_actors_us2();
        clear_large_picture(0);
        g_draw_enable_mask = DRAW_SKY | DRAW_MOBYS | DRAW_EFFECTS | DRAW_LETTERBOX;
        RenderFrame_us2();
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
