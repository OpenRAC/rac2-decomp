#ifndef GAME_MOVIE_H
#define GAME_MOVIE_H

/* The movie player. */

#include "common.h"

struct TimeStamp;
struct ViBuf;
struct VideoDec;
struct VoBuf;

extern int VideoBufferTakeTimestamp(struct ViBuf *buf, struct TimeStamp *stamp);
extern void cutscene_end_scripted(void);
extern int cutscene_update_scripted_actors(void);
extern void hud_draw_planet_name(int alpha);
extern void load_run_async_and_wait(void *arg, int *status);
extern int mpeg_add_stream_callback(struct VideoDec *dec, int type, int number, int (*callback)(void *, void *,
    void *), void *arg);
extern int mpeg_audio_init(char *audio, void *data, int size, char *staging);
extern void mpeg_begin_movie_playback(s32 sector, s32 size, void *file_entry, s32 mode, s32 flag);
extern int mpeg_dec_callback_add_dma(void);
extern int mpeg_dec_callback_get_timestamp(void *unusedArg, void *reply);
extern int mpeg_dec_callback_restore_state(void);
extern int mpeg_dec_callback_save_state(void);
extern int mpeg_dec_init(char *dec, unsigned char *data, int size, void *input, void *tags, int count, void *stamps,
    int stamp_count);
extern int mpeg_dec_print_message(void *unusedArg, int *object);
extern int mpeg_dec_run_loop(struct VideoDec *dec);
extern s32 mpeg_dec_send_packet(struct VideoDec *dec);
extern void func_003518C8(struct VideoDec *dec);
extern char *mpeg_get_ring_buffer_position(struct VoBuf *buf);
extern int mpeg_is_decoder_drained(void *decoder);
extern int mpeg_play_movie_by_id(unsigned int id);
extern s32 mpeg_read_disc_sectors(u8 *reader, u8 *dest, s32 byteCount, s32 failFlag);
extern int mpeg_release_video_frame(void);
extern int mpeg_restore_ipu_dma_state(struct ViBuf *buf);
extern int mpeg_save_ipu_dma_state(struct ViBuf *buf);
extern void mpeg_start_dma3(unsigned int control);
extern void mpeg_start_dma4(unsigned int control);
extern int mpeg_vibuf_addr_to_slot(struct ViBuf *buf, unsigned int address);
extern int mpeg_vibuf_reset(struct ViBuf *buf);
extern int mpeg_vibuf_stop_dma(int *vibuf);
extern char *mpeg_vobuf_get_next_frame(struct VoBuf *buf);
extern void mpeg_vobuf_init(volatile s32 *pool, s32 param0, s32 frames, s32 frameCount);
extern s32 mpeg_vobuf_is_empty(struct VoBuf *pool);
extern void mpeg_vobuf_reset(u8 *pool);
extern void scTag2(unsigned long *tag, unsigned int address, unsigned int id, unsigned int rows);
extern void scene_end_playback(void);
extern void scene_init_list(int level);
extern void scene_init_playback_state(void);
extern void scene_load_texture_block(void);
extern void scene_reset_state_on_start(void);
extern void scene_trigger_update(void *self);
extern void scene_update_backdrop_quads(void);
extern void ship_draw_engine_flames(void *object);
extern int transition_update_scene(void);
extern s32 videoDecGetState(struct VideoDec *dec);
extern void voBufDecCount(struct VoBuf *buf);

#endif /* GAME_MOVIE_H */
