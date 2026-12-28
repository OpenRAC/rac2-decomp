#include "common.h"
#include "structs/draw.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"
#include "structs/disc_table.h"
#include "game/ui.h"

extern unsigned int g_scene_played_bits[];
extern char g_str_movie_name[];
extern DiscTable g_disc_table;
extern ScenePlaybackState g_scene_playback_state;

typedef struct {
    unsigned long long texture;
    unsigned short image, palette;
    unsigned char width, height;
    short format;
} Texture;
typedef struct {
    Texture entry0;
    Texture desc;    /* the picture around the movie */
    Texture letters; /* the Korean letters */
    unsigned long long letters_mode;
} Graphics;

extern Graphics g_texture_upload_params;
extern int g_current_game_mode MACRO_ADDR, g_play_frame_count MACRO_ADDR, g_vram_frame_base MACRO_ADDR;
extern char *g_effect_texture_data;
extern LevelMemory g_level_memory;
extern unsigned char g_language;
extern int sceGsSyncVCallback(void *);
extern int sceGsSyncV(int);
extern int sceGsExecLoadImage(void *,void *);

/* Loads the movie and its pictures, plays it from aligned workspace, then restores the GS. The Korean release also has
   a picture with Korean letters: it goes behind the picture around the movie. */
int mpeg_play_movie_by_id_kr(unsigned int id)
{
    typedef struct {
        long q[12];
    } LoadImage __attribute__((aligned(16)));
    LoadImage image;
    DiscTable *table;
    int *sectors, *sizes;
    int index, data, size, bytes;
    char *arena, *work, *buffer;
    Texture *desc;
    Graphics *graphics;
    int result = 1;
    long low, high, palette;
    unsigned long letters;
    unsigned long long texture;

    g_current_game_mode = result;
    if (id<0xB1) *(unsigned int *)((id >> 2) * 4 + (int)g_scene_played_bits)|=result<<(id&31);
    index = cutscene_map_id_to_index(id);
    table = &g_disc_table;
    sectors = &table->movies[0].sector;
    sizes = &table->movies[0].size;
    data = *(int *)((((index*2)|1)*8)+(int)sectors)+table->movies_base;
    size = *(int *)((((index*2)|1)*8)+(int)sizes);
    g_sound_state.reverb_commands|=REVERB_OFF;
    g_scene_playback_state.buffer = 0;
    g_scene_playback_state.frame = 0;
    snd_set_reverb_ex(2, 0, 0, 0, 0);
    VU1_syncChain(CHAIN_END);
    sceGsSyncV(0);
    g_play_frame_count = 1+g_play_frame_count;
    VU1_sendChain();
    VU1_swapChain();
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    FadeToBlack(4);
    FlushCache(0);
    snd_clear_all_voices();
    snd_wait_for_music_idle();
    snd_CheckLoadInProgress(0);
    arena = (char *)(g_level_memory.classes-0x2C0000);
    work = arena-0xE0000;
    buffer = work-0x4000;
    bytes = *(int *)((index<<4)+(int)sizes);
    load_read_disc_with_pause(buffer, *(int *)((index<<4)+(int)sectors)+table->movies_base, (bytes+0x7FF)/0x800);
    graphics = &g_texture_upload_params;
    desc = &graphics->desc;
    g_scene_playback_state.buffer = (int)buffer;
    g_scene_playback_state.frame = 0;
    sceGsSetDefLoadImage(&image, ((g_vram_frame_base+0x400)<<8)>>16, (short)((result<<desc->width)>>6), desc->format, 0, 0, result<<desc->width, result<<desc->height);
    FlushCache(0);
    sceGsExecLoadImage(&image, g_effect_texture_data+(desc->image<<4));
    gfx_wait_paths_idle(0, 0);
    /* The Korean letters go behind the picture. */
    letters = g_vram_frame_base+0x20400;
    letters >>= 8;
    sceGsSetDefLoadImage(&image, (short)letters, (short)((result<<graphics->letters.width)>>6), graphics->letters.format, 0, 0, result<<graphics->letters.width, result<<graphics->letters.height);
    FlushCache(0);
    sceGsExecLoadImage(&image, g_effect_texture_data+(graphics->letters.image<<4));
    gfx_wait_paths_idle(0, 0);
    letters |= ((long)((result<<graphics->letters.width)>>6)<<14);
    letters |= ((long)graphics->letters.format<<20);
    letters |= ((long)desc->width<<26);
    letters |= ((long)graphics->letters.height<<30);
    palette = ((long)(g_vram_frame_base>>8)<<37) | 0x400000000L;
    letters |= palette;
    letters |= 0x4000000000000000UL;
    graphics->letters.texture = letters;
    graphics->letters_mode = 0x80000004CC007FFBUL;
    sceGsSetDefLoadImage(&image, (short)(g_vram_frame_base>>8), 1, 0, 0, 0, 8, 2);
    FlushCache(0);
    sceGsExecLoadImage(&image, g_effect_texture_data+(desc->palette<<4));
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
    sceGsExecLoadImage(&image, g_effect_texture_data+(graphics->letters.palette<<4));
    gfx_wait_paths_idle(0, 0);
    graphics->desc.texture = 0;
    graphics->letters.texture = 0;
    graphics->letters_mode = 0;
    VU1_initChain();
    FadeToBlack(4);
    g_current_game_mode = GAME_MODE_SPACE;
    g_sound_state.reverb_commands|=REVERB_ON;
    return result;
}
