#include "common.h"
#include "game/render.h"
#include "game/audio.h"
#include "globals/disc_player_seq_state.h"
#include "structs/level_memory.h"
/* cam_init_scene_state (204 bytes, boot + 27 levels): fills the g_fading_text_style block. The 0x60000
 * reset of g_packet_buffer_size is written before the coordinate stores; its constant then dies at the
 * second coordinate's addition, which gives retail's order of the two additions. */
extern int sceGsSyncV(int);
extern LevelMemory g_level_memory;
extern DiscPlayerSeqState g_fading_text_style;
extern int g_play_frame_count __attribute__((sda));
extern int g_packet_buffer_size __attribute__((sda));
extern int g_packet_buffer_offset __attribute__((sda));
extern float g_black_fade __attribute__((sda));
extern int g_vram_frame_base __attribute__((sda));

/* Sets up the camera and screen state for a new scene and resets the clock values it uses. */
void cam_init_scene_state(void)
{
    int x, y, z;
    VU1_syncChain(1UL);
    sceGsSyncV(0);
    g_play_frame_count++;
    y = g_level_memory.draw_lists[1];
    x = g_level_memory.draw_lists[0];
    z = g_packet_buffer_size;
    g_fading_text_style.buffers[5] = z - 0x60000;
    g_packet_buffer_size = 0x60000;
    g_fading_text_style.buffers[0] = x + 0x60000;
    g_fading_text_style.buffers[1] = y + 0x60000;
    g_fading_text_style.buffers[2] = g_fading_text_style.buffers[0] + 0xD0800;
    g_packet_buffer_offset = 0x2000;
    VU1_initChain();
    snd_clear_all_voices();
    g_fading_text_style.buffers[6] = g_vram_frame_base;
    g_fading_text_style.state = 0;
    g_black_fade = 1.0f;
}
