#include "common.h"
#include "game/ui.h"
#include "structs/movie.h"


/* mpeg_vibuf_align_pending_bytes : rounds a field to a multiple of 2048 under a semaphore */


/* mpeg_vibuf_get_queued_bytes : waits, then combines two fields shifted by 11 */


/* a % b as a helper: once inlined, its zero-divisor check is tested against $0 */
static inline int ring_mod(int a, int b) { return a % b; }


/* viBufModifyPts : walks the transfer ring, trimming one message out of the slots */
/* Calls an engine helper and returns 1. */
/* Passes the free-space query on to the video buffer inside the decoder. */
/* Forwards the byte count to the object's transfer buffer. */
/* Measured target: byte-identical across all 27 levels. */

/* Shuts down the video decoder's buffer and then the decoder itself. */
extern char *g_movie_player_state[] __attribute__((sda));

/* Returns how many bytes are waiting in the decoder's video buffer. */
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
extern void *mpeg_vobuf_get_next_frame(char *);
extern void mpeg_build_frame_packet_pal(void *, void *, int, int, int);

/* Main video decode loop: waits for a free output frame, decodes into it, and passes it on until stopped. */
int mpeg_dec_run_loop_pal(void *decoder)
{
    int *object = decoder;
    int result = 1;
    void *packet;
    int i;

    while (mpeg_read_indirect_word(object) == 0) {
        if (videoDecGetState((u8 *)object) == 1) {
            result = -1;
            STUB_printf(g_str_mpeg_dec_loop_message);
            break;
        }
        while ((packet = mpeg_vobuf_get_next_frame(g_movie_player_state[0] + 0xD9168)) == 0)
            mpeg_start_decoder_dma();
        if (mpeg_set_output_buffer(object, packet, 0x340) < 0)
            mpeg_set_debug_value(g_str_mpeg_dec_loop_debug);
        if (object[2] == 0) {
            int a = object[0];
            int b = object[1];
            for (i = 0; i < *(int *)(g_movie_player_state[0] + 0xD9178); i++)
                mpeg_build_frame_packet_pal(*(char **)(g_movie_player_state[0] + 0xD916C) + i * 0x138C0 + 0x40,
                              *(char **)(g_movie_player_state[0] + 0xD9168) + i * 0xD0000, a, b, i);
        }
        mpeg_vobuf_advance_write((u8 *)(g_movie_player_state[0] + 0xD9168));
        mpeg_start_decoder_dma();
    }
    sceMpegReset(object);
    return result;
}
