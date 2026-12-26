/* PlayBonusReelWithGameLoop_us2, the USA v2.00 copy of PlayBonusReelWithGameLoop: the same C, where rename mc_update_state becomes mc_update_state_us2; rename cutscene_update_scripted_actors becomes cutscene_update_scripted_actors_us2; rename RenderFrame becomes RenderFrame_us2. */
#include "common.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "globals/scene_playback_state.h"
#include "globals/moby_pool_start.h"

extern MobyPoolStart *g_moby_pool_start MACRO_ADDR;
extern ScenePlaybackState g_scene_playback_state;
extern int g_current_game_mode;
extern int g_requested_game_mode;
extern int g_gfx_pass_mode __attribute__((sda));
extern int g_render_layer_flags __attribute__((sda));
extern int g_frame_counter_3;
extern int g_frame_counter_3_gp SDATA(D_001B1598);
extern int g_current_game_mode_gp SDATA(D_001A8BB0);

extern void cutscene_start_scripted(void);
extern void mc_update_state_us2(void);
extern int cutscene_update_scripted_actors_us2(void);
extern void RenderFrame_us2(void);
extern int sceGsSyncV(int);
extern void cutscene_end_scripted(void);

/* Plays the bonus reel while the game loop keeps running (USA v2.00). */
int PlayBonusReelWithGameLoop_us2(int unused)
{
    MobyPoolStart *prev;
    MobyPoolStart *entry;
    int i;
    int value;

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
    g_current_game_mode = 2;
    do {
        SubmitBufferedDmaChain();
        gfx_swap_packet_buffer();
        PutDrawBufferSmall();
        gfx_queue_second_strip_packet();
        gfx_append_draw_list_header();
        mc_update_state_us2();
        gfx_build_view_matrices();
        moby_update_watched_objects();
        gfx_write_clear_color_packets();
        g_gfx_pass_mode = -1;
        pad_poll_ports();
        value = cutscene_update_scripted_actors_us2();
        gfx_append_draw_list_buffer_tag(0);
        g_render_layer_flags = 0x131;
        RenderFrame_us2();
        if (g_requested_game_mode != -2) {
            g_current_game_mode = g_requested_game_mode;
            g_requested_game_mode = -2;
        }
        gfx_wait_for_dma_status_bits(1);
        sceGsSyncV(0);
        g_frame_counter_3_gp = g_frame_counter_3 + 1;
    } while (g_current_game_mode == 2);
    g_current_game_mode_gp = 0;
    cutscene_end_scripted();
    return value;
}
