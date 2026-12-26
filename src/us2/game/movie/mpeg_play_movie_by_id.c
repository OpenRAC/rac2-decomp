#include "common.h"
#include "structs/voice.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern unsigned int g_request_flag_table[];
extern char g_str_movie_name[];
extern char g_copy_setup_data[];
typedef struct { char pad[0x34]; int frame; char pad38[0x14]; int buffer; } Scene;
extern Scene g_scene_playback_state;
typedef struct { unsigned long long texture; unsigned short image, palette; unsigned char width,height; short format; } Texture;
typedef struct { char pad[0x20]; Texture desc; } Graphics;
extern Graphics g_texture_upload_params;
extern int g_current_game_mode MACRO_ADDR, g_frame_counter_3 MACRO_ADDR, g_vram_frame_base MACRO_ADDR;
extern char *g_texture_data_base;
typedef struct { char pad[0x6C]; int arena; } Runtime;
extern Runtime g_loader_memory;
extern unsigned char g_language;
extern void snd_set_reverb_ex(int,int,int,int,int);
extern int func_00126288(void *,short,short,short,short,short,short,short);
extern int sceGsSyncVCallback(void *);
extern int sceGsSyncV(int);
extern int sceGsExecLoadImage(void *,void *);
extern int mpeg_play_movie_2(int,int,void *,void *,int,int);

/* func_US2_002ECC48, the USA v2.00 copy of func_002EBDF0: the same C, where the texture
   descriptor's width and height become bytes and a format field at 0xE replaces the constant 0x13.
   Loads the movie and its texture, plays it from aligned workspace, then restores the GS. */
int mpeg_play_movie_by_id_us2(unsigned int id) {
    typedef struct {
        long q[12];
    } LoadImage __attribute__((aligned(16)));
    LoadImage image;
    char *table;
    int *sectors, *sizes;
    int index, data, size, bytes;
    char *arena, *work, *buffer;
    Texture *desc;
    Graphics *graphics;
    int result = 1;
    long low, high;
    unsigned long long texture;
    g_current_game_mode = result;
    if (id<0xB1) *(unsigned int *)((id >> 2) * 4 + (int)g_request_flag_table)|=result<<(id&31);
    index = cutscene_map_id_to_index(id);
    table = g_copy_setup_data;
    sectors = (int *)(table+8);
    sizes = (int *)(table+12);
    data = *(int *)((((index*2)|1)*8)+(int)sectors)+*(int *)(table + 4);
    size = *(int *)((((index*2)|1)*8)+(int)sizes);
    g_sound_state.reverb_commands|=REVERB_OFF;
    g_scene_playback_state.buffer = 0;
    g_scene_playback_state.frame = 0;
    snd_set_reverb_ex(2, 0, 0, 0, 0);
    gfx_wait_for_dma_status_bits(1);
    sceGsSyncV(0);
    g_frame_counter_3 = 1+g_frame_counter_3;
    SubmitBufferedDmaChain();
    gfx_swap_packet_buffer();
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    FadeToBlack(4);
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    snd_CheckLoadInProgress(0);
    arena = (char *)(g_loader_memory.arena-0x2C0000);
    work = arena-0xE0000;
    buffer = work-0x4000;
    bytes = *(int *)((index<<4)+(int)sizes);
    load_read_disc_with_pause(buffer, *(int *)((index<<4)+(int)sectors)+*(int *)(table + 4), (bytes+0x7FF)/0x800);
    graphics = &g_texture_upload_params;
    desc = &graphics->desc;
    g_scene_playback_state.buffer = (int)buffer;
    g_scene_playback_state.frame = 0;
    func_00126288(&image, ((g_vram_frame_base+0x400)<<8)>>16, (short)((result<<desc->width)>>6), desc->format, 0, 0, result<<desc->width, result<<desc->height);
    FlushCache(0);
    sceGsExecLoadImage(&image, g_texture_data_base+(desc->image<<4));
    gfx_wait_paths_idle(0, 0);
    func_00126288(&image, (g_vram_frame_base<<8)>>16, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&image, g_texture_data_base+(desc->palette<<4));
    gfx_wait_paths_idle(0, 0);
    low = ((long)((result<<desc->width)>>6)<<14) | (long)((g_vram_frame_base+0x400)>>8);
    low = low | ((long)desc->format<<20);
    low = low | ((long)desc->width<<26);
    low = low | ((long)desc->height<<30);
    high = ((long)(g_vram_frame_base>>8)<<37) | 0x400000000L;
    texture = (low | high) | 0x4000000000000000ULL;
    graphics->desc.texture = texture;
    result = mpeg_play_movie_2(data, size, (void *)(((int)arena+63)&-64), (void *)(((int)work+63)&-64), g_language, 0)!=0;
    sceGsSyncV(0);
    gfx_wait_paths_idle(0, 0);
    sceGsSyncVCallback(g_str_movie_name);
    sceGsExecLoadImage(&image, g_texture_data_base+(graphics->desc.palette<<4));
    gfx_wait_paths_idle(0, 0);
    graphics->desc.texture = 0;
    gfx_reset_packet_buffer();
    FadeToBlack(4);
    g_current_game_mode = 6;
    g_sound_state.reverb_commands|=REVERB_ON;
    return result;
}
