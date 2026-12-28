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
#include "structs/movie/mpeg_play_movie.h"

extern DiscTable g_disc_table;

/* One picture of the movie screen: its TEX0 word, where the image and its palette are, and its size as powers of two. */
typedef struct {
    u64 packet;
    unsigned short image, palette;
    unsigned char width, height;
    short psm;
} MovieDisplay;

extern int g_movie_play_size, g_movie_play_sector;
extern char g_str_no_movie_message[];
extern int g_movie_request_queue[];
extern int g_movie_work_buffers[];
extern MovieDisplay g_movie_display_slots[];
extern char *g_movie_texture_base;
extern int *g_movie_play_file_entry;
extern int g_movie_play_flag;
extern int g_movie_play_mode MACRO_ADDR;
extern int g_movie_next_size __attribute__((sda));
extern int g_movie_chunk_state[];
extern char g_str_movie_name[];
extern void resident_msg_box_init_short_alt_kr(void *, int);
extern int sceGsExecLoadImage(void *,void *);
extern void mc_update_state_kr(void);
extern int sceGsSyncVCallback(void *);

/* Plays the current movie. With no stream it shows a message and ends the movie state. Otherwise it uploads the picture
   around the movie, the picture with Korean letters and their palette, waits until the sound streams are idle, then plays
   movies until the list ends. At the end it restores the texture, clears the slots and starts the next scene or goes back
   to the game. */
void mpeg_play_movie_kr(void)
{
    long packet[12] __attribute__((aligned(16)));
    long tex0;
    long base, letters_base;
    long palette_flags;
    int textureIndex;
    int queued_movie_id, queue_status, finished, result;
    int decode_buffer_a, decode_buffer_b, toc_index;
    MovieDisplay *displays;
    char *chunk_buffer;
    MovieDisplay *display;
    Stream_5FB8 *stream;
    MovieDisplay *slot;

    if (g_movie_play_size == 0) {
        resident_msg_box_init_short_alt_kr(g_str_no_movie_message,-1);
        req_flush_queue(g_movie_request_queue);
        game_mode_end(0,0);
        return;
    }
    decode_buffer_a = g_movie_work_buffers[3];
    decode_buffer_b = g_movie_work_buffers[5];
    chunk_buffer = (char *)(decode_buffer_b + 0xE0000);
    VU1_syncChain(1);
    textureIndex = 1;
    displays = g_movie_display_slots;
    display = &displays[textureIndex];
    base = 0x3CF0;
    letters_base = 0x3EF0;
    sceGsSetDefLoadImage(packet,(short)base,(short)((1 << display->width) >> 6),display->psm,0,0,(short)(1 << display->width),(short)(1 << display->height));
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + display->image * 16);
    gfx_wait_paths_idle(0,0);
    sceGsSetDefLoadImage(packet,(short)letters_base,(short)((1 << displays[2].width) >> 6),displays[2].psm,0,0,(short)(1 << displays[2].width),(short)(1 << displays[2].height));
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + displays[2].image * 16);
    gfx_wait_paths_idle(0,0);
    palette_flags = 0x79D8400000000L;
    tex0 = ((long)((1 << displays[2].width) >> 6) << 14) | (long)letters_base;
    tex0 = tex0 | ((long)displays[2].psm << 20);
    tex0 = tex0 | ((long)display->width << 26);
    tex0 = tex0 | ((long)displays[2].height << 30);
    tex0 = tex0 | palette_flags;
    displays[3].packet = 0x80000004CC007FFBULL;
    tex0 = tex0 | 0x4000000000000000ULL;
    displays[2].packet = tex0;
    sceGsSetDefLoadImage(packet,0x3CEC,1,0,0,0,8,2);
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + display->palette * 16);
    gfx_wait_paths_idle(0,0);
    tex0 = ((long)((1 << display->width) >> 6) << 14) | (long)base;
    tex0 = tex0 | ((long)display->psm << 20);
    tex0 = tex0 | ((long)display->width << 26);
    tex0 = tex0 | ((long)display->height << 30);
    tex0 = tex0 | palette_flags;
    tex0 = tex0 | 0x4000000000000000ULL;
    displays[textureIndex].packet = tex0;
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    snd_CheckLoadInProgress(0);
    g_music_state.queued_secondary_track = -1;
    while (g_memcard_state.state >= CARD_FORMAT || g_memcard_state.job >= 0) mc_update_state_kr();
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
    sceGsExecLoadImage(packet,g_movie_texture_base + slot->palette * 16);
    gfx_wait_paths_idle(0,0);
    gfx_reset_record_list();
    slot->packet = 0;
    g_movie_display_slots[2].packet = 0;
    g_movie_display_slots[3].packet = 0;
    VU1_initChain();
    if (result == 0 && queue_status == 1) game_mode_begin(GAME_MODE_CUTSCENE, GAME_MODE_STAYS,queued_movie_id,0,0);
    else game_mode_end(0,0);
}
