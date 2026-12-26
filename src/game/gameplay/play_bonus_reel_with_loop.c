#include "common.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/save.h"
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
extern int cutscene_update_scripted_actors(void);
extern int sceGsSyncV(int);
extern void cutscene_end_scripted(void);

/* Links the queued scene entries' mobys to their predecessors, then runs its own game loop (mode
   2) with scripted actors until the game mode changes. Returns the last result of the actor
   update. */
int PlayBonusReelWithGameLoop(int unused)
{
    MobyPoolStart *previous;
    MobyPoolStart *entry;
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
                    entry->previous = previous;
                    previous = entry;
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
        mc_update_state();
        gfx_build_view_matrices();
        moby_update_watched_objects();
        gfx_write_clear_color_packets();
        g_gfx_pass_mode = -1;
        pad_poll_ports();
        update_result = cutscene_update_scripted_actors();
        gfx_append_draw_list_buffer_tag(0);
        g_render_layer_flags = 0x131;
        RenderFrame();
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
    return update_result;
}
