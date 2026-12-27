#include "common.h"
#include "game/ui.h"
#include "structs/movie.h"
#include "game/movie.h"

extern int DIntr(void);
extern int SignalSema(int);
extern int WaitSema(int);

/* mpeg_vibuf_align_pending_bytes : rounds a field to a multiple of 2048 under a semaphore */

/* mpeg_vibuf_get_queued_bytes : waits, then combines two fields shifted by 11 */

extern int sceMpegAddStrCallback();

extern void mpeg_vibuf_get_free_regions(int *owner, int *first_address, int *first_count,
                         int *second_address, int *second_count);

extern int voBufIsFull(VoBuf *);

extern void EIntr(void);

/* Rounds the waiting byte count up to a whole 2048-byte sector. */
/* rac1-decomp src/game/movie/vibuf.c: viBufFlush() */
void mpeg_vibuf_align_pending_bytes(ViBuf *buf) {
    WaitSema(buf->sema);
    buf->new_bytes = ((buf->new_bytes + VI_SLOT_SIZE - 1) / VI_SLOT_SIZE) * VI_SLOT_SIZE;
    SignalSema(buf->sema);
}

/* a % b as a helper: once inlined, its zero-divisor check is tested against $0 */
static inline int ring_mod(int a, int b) { return a % b; }

/* viBufModifyPts : walks the transfer ring, trimming one message out of the slots */
/* rac1-decomp src/game/movie/vibuf.c: viBufModifyPts() */
int viBufModifyPts(ViBuf *buf, TimeStamp *new_stamp) {
    int i = (buf->next_stamp - buf->used_stamps + buf->stamp_count) % buf->stamp_count;
    int size = buf->slot_count << VI_SLOT_LOG2;
    int goes_on = 1;
    TimeStamp *stamp;

    if (buf->used_stamps > 0) {
        while (goes_on && (stamp = &buf->stamps[i])->len != 0 && new_stamp->len != 0) {
            if (ring_mod(stamp->pos + size - new_stamp->pos, size) < new_stamp->len) {
                int overlap = new_stamp->pos + new_stamp->len - stamp->pos;
                if (stamp->len < overlap) {
                    overlap = stamp->len;
                }
                stamp->pos = (stamp->pos + overlap) % size;
                stamp->len -= overlap;
                if (stamp->len == 0) {
                    if (stamp->pts >= 0) {
                        stamp->pts = -1;
                        stamp->dts = -1;
                        stamp->pos = 0;
                        stamp->len = 0;
                    }
                    buf->used_stamps = (buf->used_stamps - 1 < 0) ? 0 : buf->used_stamps - 1;
                }
            } else {
                goes_on = 0;
            }
            i = (i + 1) % buf->stamp_count;
        }
    }
    return 0;
}

/* Adds a timestamp entry to the video buffer's list, if there is room. */
int mpeg_vibuf_add_timestamp(ViBuf *buf, TimeStamp *stamp, int unusedArg)
{
    int result = 0;
    WaitSema(buf->sema);
    if (buf->used_stamps < buf->stamp_count) {
        viBufModifyPts(buf, stamp);
        if (stamp->pts >= 0 || stamp->dts >= 0) {
            buf->stamps[buf->next_stamp].pts = stamp->pts;
            buf->stamps[buf->next_stamp].dts = stamp->dts;
            buf->stamps[buf->next_stamp].pos = stamp->pos;
            buf->stamps[buf->next_stamp].len = stamp->len;
            buf->used_stamps++;
            buf->next_stamp = (buf->next_stamp + 1) % buf->stamp_count;
        }
        result = 1;
    }
    SignalSema(buf->sema);
    return result;
}

/* Calls an engine helper and returns 1. */
/* rac1-decomp src/game/movie/videodec.c: videoDecSetStream() */
int mpeg_add_stream_callback(VideoDec *dec, int type, int number, int (*callback)(void *, void *, void *), void *arg) {
    sceMpegAddStrCallback(dec, type, number, (int)callback, (int)arg);
    return 1;
}

/* Passes the free-space query on to the video buffer inside the decoder. */
/* rac1-decomp src/game/movie/videodec.c: videoDecBeginPut() */
void mpeg_dec_get_free_regions(VideoDec *dec, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    mpeg_vibuf_get_free_regions(&dec->input, first, first_size, second, second_size);
}

/* Forwards the byte count to the object's transfer buffer. */
/* rac1-decomp src/game/movie/videodec.c: videoDecBeginPut() */
void mpeg_dec_add_pending_bytes(VideoDec *dec, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    mpeg_vibuf_add_pending_bytes(&dec->input, first, first_size, second, second_size);
}

/* Sets the video decoder's state to 0. */
void mpeg_dec_reset_state(VideoDec *dec) { dec->state = VIDEO_RUNS; }

extern int mpeg_return_one(void *);

/* Shuts down the video decoder's buffer and then the decoder itself. */
/* rac1-decomp src/game/movie/videodec.c: videoDecDelete() */
int mpeg_dec_shutdown(VideoDec *dec) {
    mpeg_vibuf_stop_dma(&dec->input);
    mpeg_return_one(dec);
    return 1;
}

/* Tells the video decoder to stop. */
void mpeg_dec_abort(VideoDec *dec) { dec->state = VIDEO_ABORT; }

s32 videoDecGetState(VideoDec *dec) { return dec->state; }

/* Sets the video decoder's state and returns the old state. */
s32 mpeg_dec_swap_state(VideoDec *dec, s32 state) {
    s32 old_state = dec->state;
    dec->state = state;
    return old_state;
}

extern MovieState *g_movie_player_state[] __attribute__((sda));

/* Adds a timestamp for a chunk of video data to the decoder's buffer. */
int mpeg_dec_add_timestamp(VideoDec *dec, long pts, long dts, int end, int count)
{
    TimeStamp stamp;
    stamp.pts = pts;
    stamp.dts = dts;
    stamp.pos = end - dec->input.data;
    stamp.len = count;
    return mpeg_vibuf_add_timestamp(&g_movie_player_state[0]->video.input, &stamp, dec->input.data);
}

/* Returns how many bytes are waiting in the decoder's video buffer. */
/* rac1-decomp src/game/movie/videodec.c: videoDecBeginPut() */
int mpeg_dec_get_queued_bytes(VideoDec *dec, unsigned char **first, int *first_size, unsigned char **second, int *second_size) {
    return mpeg_vibuf_get_queued_bytes(&dec->input, first, first_size, second, second_size);
}

/* mpeg_dec_send_packet : builds a 16-byte packet (a 4-byte header copied from g_mpeg_packet_header and a
   12-byte body), asks the object for the two memory ranges it holds, and moves them into
   the packet.  The two addresses are turned into 32-bit engine addresses. */
typedef struct { char tag[4]; } MpegVibufAlignHeader;

typedef struct { MpegVibufAlignHeader header; char body[12]; } MpegDecSendPacket;

extern MpegVibufAlignHeader g_mpeg_packet_header;

extern s32 mpeg_copy_split_buffer(u32 first_address, s32 first_count, u32 second_address,
                         s32 second_count, void *packet, s32 header_size, s32 unused1,
                         s32 unused2);

/* These wrappers have different targets in the level programs. */
extern void mpeg_dec_get_free_regions_any(VideoDec *, s32 *, s32 *, s32 *, s32 *);
extern void mpeg_dec_add_pending_bytes_any(VideoDec *, s32);

/* Takes the video data that is ready, sends it for decoding, and marks the decoder as running if idle. */
s32 mpeg_dec_send_packet(VideoDec *dec)
{
    MpegDecSendPacket packet;
    s32 first_address, first_count, second_address, second_count;
    s32 result;

    packet.header = g_mpeg_packet_header;
    mpeg_dec_get_free_regions_any(dec, &first_address, &first_count, &second_address, &second_count);
    if (first_count + second_count < 4) {
        return 0;
    }
    result = mpeg_copy_split_buffer((first_address & 0x0FFFFFFF) | 0x20000000, first_count,
                            (second_address & 0x0FFFFFFF) | 0x20000000, second_count,
                            &packet, 4, 0, 0);
    mpeg_dec_add_pending_bytes_any(&g_movie_player_state[0]->video, result);
    mpeg_vibuf_align_pending_bytes(&dec->input);
    if (dec->state == VIDEO_RUNS) {
        dec->state = VIDEO_ENDS;
    }
    return 1;
}

/* Starts the video decoder: resets its buffer, runs the decode loop, and waits until it is told to stop. */
void mpeg_dec_start(VideoDec *dec)
{
    MovieState *base;
    mpeg_vibuf_reset(&dec->input);
    mpeg_vobuf_reset(&g_movie_player_state[0]->output);
    mpeg_dec_run_loop(dec);
    base = g_movie_player_state[0];
    while (base->output.count) {
        if (videoDecGetState(dec) == VIDEO_ABORT) break;
        base = g_movie_player_state[0];
    }
    mpeg_dec_swap_state(dec, VIDEO_DONE);
}

extern void STUB_printf();
extern char g_str_mpeg_dec_loop_message[];
extern char g_str_mpeg_dec_loop_debug[];
extern int mpeg_read_indirect_word(void *);
extern void sceMpegReset(void *);
extern int mpeg_set_output_buffer(void *, void *, int);

/* Main video decode loop: waits for a free output frame, decodes into it, and passes it on until stopped. */
int mpeg_dec_run_loop(VideoDec *dec)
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
                mpeg_build_frame_packet(g_movie_player_state[0]->output.packets + i * VO_PACKET_SIZE + 64,
                              g_movie_player_state[0]->output.frames + i * VO_FRAME_SIZE, width, height, i);
        }
        mpeg_vobuf_advance_write(&g_movie_player_state[0]->output);
        mpeg_start_decoder_dma();
    }
    sceMpegReset(dec);
    return result;
}

extern char g_str_mpeg_dec_message[];
extern void STUB_printf(void *, int);

/* Prints a message about the video decoder. */
int mpeg_dec_print_message(void *unusedArg, int *object) {
    STUB_printf(g_str_mpeg_dec_message, object[1]);
    return 1;
}

/* Video decoder callback that adds more data to the input buffer. */
int mpeg_dec_callback_add_dma(void)
{
    extern int viBufAddDMA(void *);
    mpeg_start_decoder_dma();
    viBufAddDMA(&g_movie_player_state[0]->video.input);
    return 1;
}

/* Video decoder callback that saves the DMA and IPU state. */
int mpeg_dec_callback_save_state(void) {
    mpeg_save_ipu_dma_state(&g_movie_player_state[0]->video.input);
    return 1;
}

/* Video decoder callback that restores the DMA and IPU state. */
int mpeg_dec_callback_restore_state(void) {
    mpeg_restore_ipu_dma_state(&g_movie_player_state[0]->video.input);
    return 1;
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u64 unk_08;
    /* 0x10 */ u64 unk_10;
} MpegDecCallbackGetTimestampReply;

/* Video decoder callback that fetches the timestamp of the frame being decoded. */
int mpeg_dec_callback_get_timestamp(void *unusedArg, void *reply) {
    unsigned long long timestamp[4];
    VideoBufferTakeTimestamp(&g_movie_player_state[0]->video.input, timestamp);
    ((MpegDecCallbackGetTimestampReply *)reply)->unk_08 = timestamp[0];
    ((MpegDecCallbackGetTimestampReply *)reply)->unk_10 = timestamp[1];
    return 1;
}

/* Sets up the pool of video output frame slots. */
void mpeg_vobuf_init(volatile s32 *pool, s32 param0, s32 frames, s32 frameCount) {
    s32 i;
    pool[3] = 0;
    i = 0;
    pool[0] = param0;
    pool[1] = frames;
    pool[4] = frameCount;
    pool[2] = 0;
    if (frameCount > 0) {
        frames = 0x138C0;
        param0 = 0;
        do {
            *(s32 *)(param0 + pool[1]) = 0;
            *(s32 *)(param0 + pool[1] + 4) = i;
            i++;
            param0 += frames;
        } while (i < frameCount);
    }
}

/* Does nothing. */
void mpeg_noop(void)
{
}

/* Empties the video output frame queue. */
void mpeg_vobuf_reset(u8 *pool) {
    volatile s32 *p = (volatile s32 *)pool;
    p[3] = 0;
    p[2] = 0;
}

/* lot13 -- measured bodies with sizes recorded in the catalogue. */
s32 voBufIsFull(VoBuf *a0) {
    return ((u32)a0->count ^ (u32)a0->size) < 1;
}

/* Marks the next output frame as filled and moves to the following one. */
/* rac1-decomp src/game/movie/vobuf.c: voBufIncCount() */
void mpeg_vobuf_advance_write(VoBuf *buf) {
    DIntr();
    *(int *)(buf->packets + buf->put * VO_PACKET_SIZE) = VO_FRAME_READY;
    buf->count++;
    buf->put = (buf->put + 1) % buf->size;
    EIntr();
}
