#include "common.h"
#include "structs/movie.h"
#include "game/movie.h"
#include "game/system.h"
#include "game/ui.h"
extern MovieState *g_movie_player_state[] __attribute__((sda));
extern char *g_movie_read_buffer __attribute__((sda));
extern int g_movie_buffer_base __attribute__((sda));
extern void STUB_printf(void *, ...);
struct AudioDecoderThreadArgs {
    char pad0[4];
    void (*entry)();
    void *stack;
    int stack_size;
    void *gp;
    int priority;
    char pad18[8];
    int gs_tag;
    char pad24[0xC];
};
extern int g_movie_thread_id __attribute__((sda));
extern char g_str_movie_open_failed[];
extern char g_global_pointer[] __attribute__((sda));
extern void sceMpegInit(void);
extern int CreateThread(struct AudioDecoderThreadArgs *);
extern int StartThread(int, void *);
extern int sceGsSyncVCallback(void *);
extern int AddDmacHandler(int, void *, int);
extern void kernel_process_queue_entry_d(int);
extern void mpeg_dec_start();
extern int mpeg_feed_decoder_callback();
extern int mpeg_copy_packet_to_audio_buffer();
/* mpeg_start_player(int, int, int) */
/* Starts the movie player: sets up the buffers, decoder thread and handlers, and opens the stream. Returns 1 if it opened. */
int mpeg_start_player(int stream_source, int source_mode, int callback_context) {
    struct AudioDecoderThreadArgs decoder_thread;
    int thread_id;
    int opened;
    D_CTRL |= 3;
    D_STAT = 4;
    readBufCreate(g_movie_read_buffer);
    sceMpegInit();
    mpeg_dec_init(&g_movie_player_state[0]->video, g_movie_buffer_base + 0x1D05C0, 0xEB768,
                  g_movie_player_state[0]->video_data, g_movie_buffer_base + 0x1C7180, 0x100,
                  g_movie_player_state[0]->stamps, 0x200);
    mpeg_audio_init(&g_movie_player_state[0]->audio, g_movie_player_state[0]->audio_data, 0x2000,
                  g_movie_buffer_base + 0x1D01C0);
    mpeg_add_stream_callback(&g_movie_player_state[0]->video, 0, 0, mpeg_feed_decoder_callback, g_movie_player_state[0]);
    mpeg_add_stream_callback(&g_movie_player_state[0]->video, 3, callback_context, mpeg_copy_packet_to_audio_buffer, g_movie_player_state[0]);
    mpeg_vobuf_init(&g_movie_player_state[0]->output,
                  (g_movie_buffer_base & 0x0FFFFFFF) | 0x20000000,
                  g_movie_buffer_base + 0x1A0000, 2);
    decoder_thread.stack = g_movie_player_state[0]->stack;
    decoder_thread.entry = mpeg_dec_start;
    decoder_thread.stack_size = 0x4000;
    decoder_thread.priority = 1;
    decoder_thread.gp = g_global_pointer;
    decoder_thread.gs_tag = 0;
    thread_id = CreateThread(&decoder_thread);
    g_movie_thread_id = thread_id;
    StartThread(thread_id, &g_movie_player_state[0]->video);
    if (mpeg_set_read_buffer_range(&g_movie_player_state[0]->file, stream_source, source_mode) == 0) {
        opened = 0;
        STUB_printf(g_str_movie_open_failed);
    } else {
        opened = 1;
    }
    sceGsSyncVCallback(vblankHandler);
    g_movie_player_state[0]->dmac_handler_id = AddDmacHandler(2, mpeg_release_video_frame, 0);
    kernel_process_queue_entry_d(2);
    return opened;
}
