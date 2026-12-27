#include "common.h"
#include "game/ui.h"
#include "structs/movie.h"
#include "game/movie.h"

/* a % b as a helper: once inlined, its zero-divisor check is tested against $0 */
static inline int ring_mod(int a, int b) { return a % b; }

/* Shuts down the video decoder's buffer and then the decoder itself. */
extern MovieState *g_movie_player_state[] __attribute__((sda));

/* mpeg_dec_send_packet : builds a 16-byte packet (a 4-byte header copied from g_mpeg_packet_header and a
   12-byte body), asks the object for the two memory ranges it holds, and moves them into
   the packet.  The two addresses are turned into 32-bit engine addresses. */

extern int mpeg_dec_run_loop_pal(void *);
extern void STUB_printf();
extern char g_str_mpeg_dec_loop_message[];
extern char g_str_mpeg_dec_loop_debug[];
extern int mpeg_read_indirect_word(void *);
extern void sceMpegReset(void *);
extern int mpeg_set_output_buffer(void *, void *, int);
extern void mpeg_build_frame_packet_pal(void *, void *, int, int, int);

/* Main video decode loop: waits for a free output frame, decodes into it, and passes it on until stopped. */
int mpeg_dec_run_loop_pal(void *decoder)
{
    int *object = decoder;
    int result = 1;
    void *packet;
    int i;

    while (mpeg_read_indirect_word(object) == 0) {
        if (videoDecGetState(object) == 1) {
            result = -1;
            STUB_printf(g_str_mpeg_dec_loop_message);
            break;
        }
        while ((packet = mpeg_vobuf_get_next_frame(&g_movie_player_state[0]->output)) == 0)
            mpeg_start_decoder_dma();
        if (mpeg_set_output_buffer(object, packet, 0x340) < 0)
            mpeg_set_debug_value(g_str_mpeg_dec_loop_debug);
        if (object[2] == 0) {
            int a = object[0];
            int b = object[1];
            for (i = 0; i < g_movie_player_state[0]->output.size; i++)
                mpeg_build_frame_packet_pal(g_movie_player_state[0]->output.packets + i * 0x138C0 + 0x40,
                              g_movie_player_state[0]->output.frames + i * 0xD0000, a, b, i);
        }
        mpeg_vobuf_advance_write(&g_movie_player_state[0]->output);
        mpeg_start_decoder_dma();
    }
    sceMpegReset(object);
    return result;
}
