#include "common.h"

/* func_US2_002F6E10, the USA v2.00 copy of func_002F5FB8: the same C, where the display slot's
   width and height become bytes followed by a pixel format short at 0xE (passed to the upload
   and put in TEX0 in place of 0x13), the TEX0 word sets bit 62 instead of bit 63, and the
   queued dialog voice is cleared before waiting for the sound streams. */
typedef struct { int sector; int size; } TocFile;
typedef struct {
    int header;
    int base;
    TocFile files[0];
} Toc;
extern char g_copy_setup_data[];
extern int cutscene_map_id_to_index(int);
extern void gfx_reset_packet_buffer(void);
/* The dialog voice block: v2.00 clears the queued voice id before the movie plays. */
typedef struct { char pad[0x24]; int pending_voice; } Voice_6E10;
extern Voice_6E10 g_music_state;

/* Plays the current FMV (D_001B220C, set up by func_002F5E20). With no stream it shows the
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
extern int g_memcard_state[];
extern char g_str_movie_name[];
extern void msg_box_panel_init_short_us2(int, int);
extern void req_flush_queue(void *);
extern int request_end_slot(int,int);
extern void gfx_wait_for_dma_status_bits(int);
extern int func_00126288(void *,short,short,short,short,short,short,short);
extern void FlushCache(int);
extern int sceGsExecLoadImage(void *,void *);
extern int gfx_wait_paths_idle(int,int);
extern void snd_clear_all_voices(void);
extern void snd_wait_for_music_idle(void);
extern int snd_CheckLoadInProgress(int);
extern void mc_update_state_us2(void);
extern int load_read_disc_with_pause(char *,int,int);
extern int mpeg_play_movie_2(void *,void *,char *,char *,int,int);
extern int req_pop_queue(void *,int *,int *);
extern int func_00126DC0(void *);
extern void gfx_reset_record_list(void);
extern int request_begin_slot(int,int,int,int,unsigned char *);
void mpeg_play_movie_us2(void)
{
    long packet[12] __attribute__((aligned(16)));
    long low, high;
    long base;
    long high_flags;
    int texture_index;
    int frame, status, done, result;
    int first, second, index;
    Display_5FB8 *displays;
    char *destination;
    Display_5FB8 *display;
    Stream_5FB8 *stream;
    Display_5FB8 *slot;
    if (g_movie_play_size == 0) {
        msg_box_panel_init_short_us2((int)g_str_no_movie_message,-1);
        req_flush_queue(g_movie_request_queue);
        request_end_slot(0,0);
        return;
    }
    first = g_movie_work_buffers[3];
    second = g_movie_work_buffers[5];
    destination = (char *)(second + 0xE0000);
    gfx_wait_for_dma_status_bits(1);
    texture_index = 2;
    displays = g_movie_display_slots;
    display = &displays[texture_index];
    base = 0x3F70;
    func_00126288(packet,(short)base,(short)((1 << display->width) >> 6),display->psm,0,0,(short)(1 << display->width),(short)(1 << display->height));
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + display->tex0 * 16);
    gfx_wait_paths_idle(0,0);
    func_00126288(packet,0x3F6C,1,0,0,0,16,16);
    FlushCache(0);
    sceGsExecLoadImage(packet,g_movie_texture_base + display->tex1 * 16);
    gfx_wait_paths_idle(0,0);
    high_flags = 0x7ED8400000000L;
    low = ((long)((1 << display->width) >> 6) << 14) | (long)base;
    low = low | ((long)display->psm << 20);
    low = low | ((long)display->width << 26);
    low = low | ((long)display->height << 30);
    high = low | high_flags;
    displays[texture_index].packet = high | 0x4000000000000000ULL;
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    snd_CheckLoadInProgress(0);
    g_music_state.pending_voice = -1;
    while (g_memcard_state[0x15C/4] >= 3 || g_memcard_state[0x164/4] >= 0) mc_update_state_us2();
    frame = 0;
    status = -1;
    done = 0;
    for (;;) {
        int *descriptor;
        descriptor = g_movie_play_file_entry;
        if (descriptor != 0 && descriptor[0] != 0) {
            load_read_disc_with_pause(destination,descriptor[0] + ((Toc *)g_copy_setup_data)->base,(descriptor[1] + 2047)/2048);
            g_movie_chunk_state[0x4C/4] = (int)destination;
            g_movie_chunk_state[0x34/4] = 0;
        } else {
            g_movie_chunk_state[0x4C/4] = 0;
            g_movie_chunk_state[0x34/4] = 0;
        }
        stream = (Stream_5FB8 *)g_movie_request_queue;
        result = mpeg_play_movie_2((void *)g_movie_play_sector,(void *)g_movie_play_size,(char *)((first + 63) & -64),(char *)((second + 63) & -64),g_movie_play_mode,g_movie_play_flag != 0);
        stream->mode = (result ^ 1) == 0 ? 1 : stream->mode;
        if (result != 0) { stream->mode = 1; req_flush_queue(stream); }
        if (g_movie_request_queue[0] != 0) {
            g_movie_request_queue[0]++;
            if (g_movie_request_queue[0] >= 25) g_movie_request_queue[0] = 1;
            index = cutscene_map_id_to_index(stream->frames[g_movie_request_queue[0]]);
            g_movie_play_sector = ((Toc *)g_copy_setup_data)->files[index * 2 + 1].sector + ((Toc *)g_copy_setup_data)->base;
            g_movie_next_size = ((Toc *)g_copy_setup_data)->files[index * 2 + 1].size;
        } else if (stream->active == 0) {
            done = 1;
        } else {
            req_pop_queue(stream,&frame,&status);
            if (status == 0) {
                index = cutscene_map_id_to_index(frame);
                g_movie_play_sector = ((Toc *)g_copy_setup_data)->files[index * 2 + 1].sector + ((Toc *)g_copy_setup_data)->base;
                g_movie_next_size = ((Toc *)g_copy_setup_data)->files[index * 2 + 1].size;
            } else if (status == 1) {
                done = 1;
            }
        }
        if (done) break;
    }
    snd_CheckLoadInProgress(0);
    func_00126DC0(g_str_movie_name);
    gfx_wait_paths_idle(0,0);
    slot = &g_movie_display_slots[texture_index];
    sceGsExecLoadImage(packet,g_movie_texture_base + slot->tex1 * 16);
    gfx_wait_paths_idle(0,0);
    gfx_reset_record_list();
    slot->packet = 0;
    gfx_reset_packet_buffer();
    if (result == 0 && status == 1) request_begin_slot(2,2,frame,0,0);
    else request_end_slot(0,0);
}

