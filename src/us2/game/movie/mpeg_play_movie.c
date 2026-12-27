#include "common.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/music.h"
#include "structs/memcard.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/save.h"
#include "structs/disc_table.h"
#include "game/ui.h"

extern DiscTable g_disc_table;

/* Plays the current FMV (g_movie_size, set up by mpeg_begin_movie_playback). With no stream it shows the
   message and ends the movie state. Otherwise it uploads the two movie textures into display
   slot 2, sets the slot's TEX0 word, waits for the sound streams to idle, then decodes frames into
   the two 64-aligned buffers until the stream or the scripted frame list ends, loading each
   chunk's sector and size from the table of contents. Finally it restores the texture, clears
   the slot and either chains the next scene or returns to the game. */
typedef unsigned long long U64_5FB8;
typedef struct { U64_5FB8 packet; unsigned short tex0, tex1; unsigned char width, height; short psm; } Display_5FB8;
typedef struct { int frame; short *frames; char pad[0x2C]; int field34, active, mode; } Stream_5FB8;
extern int g_movie_play_size, g_movie_play_sector;
extern char g_str_no_movie_message[];
extern int g_movie_request_queue[];
extern int g_movie_work_buffers[];
extern Display_5FB8 g_movie_display_slots[];
extern char *g_movie_texture_base;
extern int *g_movie_play_file_entry;
extern int g_movie_play_flag;
extern int g_movie_play_mode __attribute__((sda));
extern int g_movie_next_size __attribute__((sda));
extern int g_movie_chunk_state[];
extern char g_str_movie_name[];
extern void msg_box_panel_init_short_us2(int, int);
extern int sceGsExecLoadImage(void *,void *);
extern void mc_update_state_us2(void);
extern int sceGsSyncVCallback(void *);
void mpeg_play_movie_us2(void)
{
    long packet[12] __attribute__((aligned(16)));
    long low, high;
    long base;
    long highFlags;
    int textureIndex;
    int queued_movie_id, queue_status, finished, result;
    int decode_buffer_a, decode_buffer_b, toc_index;
    Display_5FB8 *displays;
    char *chunk_buffer;
    Display_5FB8 *display;
    Stream_5FB8 *stream;
    Display_5FB8 *slot;
    if (g_movie_play_size == 0) {
        msg_box_panel_init_short_us2((int)g_str_no_movie_message,-1);
        req_flush_queue(g_movie_request_queue);
        game_mode_end(0,0);
        return;
    }
    decode_buffer_a = g_movie_work_buffers[3];
    decode_buffer_b = g_movie_work_buffers[5];
    chunk_buffer = (char *)(decode_buffer_b + 0xE0000);
    VU1_syncChain(CHAIN_END);
    textureIndex = 2;
    displays = g_movie_display_slots;
    display = &displays[textureIndex];
    base = 0x3F70;
    sceGsSetDefLoadImage(packet,(short)base,(short)((1 << display->width) >> 6),display->psm,0,0,(short)(1 << display->width),(short)(1 << display->height));
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + display->tex0 * 16);
    gfx_wait_paths_idle(0,0);
    sceGsSetDefLoadImage(packet,0x3F6C,1,0,0,0,16,16);
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + display->tex1 * 16);
    gfx_wait_paths_idle(0,0);
    highFlags = 0x7ED8400000000L;
    low = ((long)((1 << display->width) >> 6) << 14) | (long)base;
    low = low | ((long)display->psm << 20);
    low = low | ((long)display->width << 26);
    low = low | ((long)display->height << 30);
    high = low | highFlags;
    displays[textureIndex].packet = high | 0x4000000000000000ULL;
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    snd_CheckLoadInProgress(0);
    g_music_state.queued_secondary_track = -1;
    while (g_memcard_state.state >= CARD_FORMAT || g_memcard_state.job >= 0) mc_update_state_us2();
    queued_movie_id = 0;
    queue_status = -1;
    finished = 0;
    for (;;) {
        int *descriptor;
        descriptor = g_movie_play_file_entry;
        if (descriptor != 0 && descriptor[0] != 0) {
            load_read_disc_with_pause(chunk_buffer,descriptor[0] + g_disc_table.movies_base,(descriptor[1] + 2047)/2048);
            g_movie_chunk_state[0x4C/4] = (int)chunk_buffer;
            g_movie_chunk_state[0x34/4] = 0;
        } else {
            g_movie_chunk_state[0x4C/4] = 0;
            g_movie_chunk_state[0x34/4] = 0;
        }
        stream = (Stream_5FB8 *)g_movie_request_queue;
        result = mpeg_play_movie_2((void *)g_movie_play_sector,(void *)g_movie_play_size,(char *)((decode_buffer_a + 63) & -64),(char *)((decode_buffer_b + 63) & -64),g_movie_play_mode,g_movie_play_flag != 0);
        stream->mode = (result ^ 1) == 0 ? 1 : stream->mode;
        if (result != 0) { stream->mode = 1; req_flush_queue(stream); }
        if (g_movie_request_queue[0] != 0) {
            g_movie_request_queue[0]++;
            if (g_movie_request_queue[0] >= 25) g_movie_request_queue[0] = 1;
            toc_index = cutscene_map_id_to_index(stream->frames[g_movie_request_queue[0]]);
            g_movie_play_sector = g_disc_table.movies[toc_index * 2 + 1].sector + g_disc_table.movies_base;
            g_movie_next_size = g_disc_table.movies[toc_index * 2 + 1].size;
        } else if (stream->active == 0) {
            finished = 1;
        } else {
            req_pop_queue(stream,&queued_movie_id,&queue_status);
            if (queue_status == 0) {
                toc_index = cutscene_map_id_to_index(queued_movie_id);
                g_movie_play_sector = g_disc_table.movies[toc_index * 2 + 1].sector + g_disc_table.movies_base;
                g_movie_next_size = g_disc_table.movies[toc_index * 2 + 1].size;
            } else if (queue_status == 1) {
                finished = 1;
            }
        }
        if (finished) break;
    }
    snd_CheckLoadInProgress(0);
    sceGsSyncVCallback(g_str_movie_name);
    gfx_wait_paths_idle(0,0);
    slot = &g_movie_display_slots[textureIndex];
    sceGsExecLoadImage(packet,g_movie_texture_base + slot->tex1 * 16);
    gfx_wait_paths_idle(0,0);
    gfx_reset_record_list();
    slot->packet = 0;
    VU1_initChain();
    if (result == 0 && queue_status == 1) game_mode_begin(GAME_MODE_CUTSCENE, GAME_MODE_STAYS,queued_movie_id,0,0);
    else game_mode_end(0,0);
}
