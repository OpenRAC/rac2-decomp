#include "common.h"
#include "game/render.h"
#include "game/audio.h"
#include "globals/disc_player_seq_state.h"
#include "globals/loader_memory.h"
/* cam_init_scene_state (204 bytes, boot + 27 levels): fills the g_disc_player_seq_state block. The 0x60000
 * reset of g_packet_buffer_size is written before the coordinate stores; its constant then dies at the
 * second coordinate's addition, which gives retail's order of the two additions. */
extern int sceGsSyncV(int);
extern LoaderMemory g_loader_memory;
extern DiscPlayerSeqState g_disc_player_seq_state;
extern int g_frame_counter_3 __attribute__((sda));
extern int g_packet_buffer_size __attribute__((sda));
extern int g_packet_buffer_offset __attribute__((sda));
extern float g_screen_fade __attribute__((sda));
extern int g_vram_frame_base __attribute__((sda));

/* Sets up the camera and screen state for a new scene and resets the clock values it uses. */
void cam_init_scene_state(void)
{
    int x, y, z;
    VU1_syncChain(1UL);
    sceGsSyncV(0);
    g_frame_counter_3++;
    y = g_loader_memory.end;
    x = g_loader_memory.start;
    z = g_packet_buffer_size;
    g_disc_player_seq_state.buffers[5] = z - 0x60000;
    g_packet_buffer_size = 0x60000;
    g_disc_player_seq_state.buffers[0] = x + 0x60000;
    g_disc_player_seq_state.buffers[1] = y + 0x60000;
    g_disc_player_seq_state.buffers[2] = g_disc_player_seq_state.buffers[0] + 0xD0800;
    g_packet_buffer_offset = 0x2000;
    VU1_initChain();
    snd_clear_all_voices();
    g_disc_player_seq_state.buffers[6] = g_vram_frame_base;
    g_disc_player_seq_state.state = 0;
    g_screen_fade = 1.0f;
}
