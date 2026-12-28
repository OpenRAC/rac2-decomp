#include "common.h"
#include "game/ui.h"
#include "structs/movie.h"
#include "game/movie.h"

extern void mpeg_build_frame_packet_kr(void *packet, void *textureAddress, int height, int width, int bufferIndex);

/* a % b as a helper: once inlined, its zero-divisor check is tested against $0 */
static inline int ring_mod(int a, int b) { return a % b; }

extern MovieState *g_movie_player_state[] __attribute__((sda));

extern void STUB_printf();
extern char g_str_mpeg_dec_loop_message[];
extern char g_str_mpeg_dec_loop_debug[];
extern int mpeg_read_indirect_word(void *);
extern void sceMpegReset(void *);
extern int mpeg_set_output_buffer(void *, void *, int);

/* Main video decode loop: waits for a free output frame, decodes into it, and passes it on until stopped. */
int mpeg_dec_run_loop_kr(VideoDec *dec)
{
    int result = 1;
    void *frame;
    int i;

    while (mpeg_read_indirect_word(dec) == 0) {
        if (videoDecGetState(dec) == VIDEO_ABORT) {
            result = -1;
            STUB_printf(g_str_mpeg_dec_loop_message);
            break;
        }
        while ((frame = mpeg_vobuf_get_next_frame(&g_movie_player_state[0]->output)) == 0)
            mpeg_start_decoder_dma();
        if (mpeg_set_output_buffer(dec, frame, VO_BLOCKS) < 0)
            mpeg_set_debug_value(g_str_mpeg_dec_loop_debug);
        if (dec->frame_count == 0) {
            int width = dec->width;
            int height = dec->height;
            for (i = 0; i < g_movie_player_state[0]->output.size; i++)
                mpeg_build_frame_packet_kr(g_movie_player_state[0]->output.packets + i * VO_PACKET_SIZE + 64,
                              g_movie_player_state[0]->output.frames + i * VO_FRAME_SIZE, width, height, i);
        }
        mpeg_vobuf_advance_write(&g_movie_player_state[0]->output);
        mpeg_start_decoder_dma();
    }
    sceMpegReset(dec);
    return result;
}

extern void STUB_printf(void *, int);
