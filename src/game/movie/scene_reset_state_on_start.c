#include "common.h"
#include "structs/draw.h"
#include "structs/gs_packet.h"
#include "structs/hero.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/save.h"
#include "globals/hero_moby_default.h"
#include "globals/scene_playback_state.h"
#include "globals/loader_memory.h"
#include "structs/disc_table.h"

extern char g_scene_music_state[];

extern short g_scene_reset_flag;

extern void level_transition_scene_start();

typedef struct {
 u8 prefix[0x30];s32 state;u8 gap0[0x1c];u8 *current;u8 gap1[0x138];s32 bank[2];
} NativeContext;

extern NativeContext g_data_bank_context;

extern u8 g_data_bank_object[];

/* One-shot init: raises an int flag, forces a state word outside {6,7} to 5, runs three calls, then clears a 16-bit global. */
/* Resets the scene state when a scene starts. */
void scene_reset_state_on_start(void)
{
    Hero *game_data = &g_hero;
    char *transition_data;
    unsigned short state_value;

    if (game_data->health.hp <= 0) {
        game_data->health.hp = 1;
    }
    music_Pause(0);

    transition_data = g_scene_music_state;
    state_value = *(unsigned short *)(transition_data + 0x72);
    if ((unsigned short)(state_value - 6) >= 2) {
        *(unsigned short *)(transition_data + 0x72) = 5;
    }
    UpdateSoundVoices();
    subtitle_clear_state();
    level_transition_scene_start(0);
    g_scene_reset_flag = 0;
}

#define MACRO_ADDR __attribute__((section(".sdata")))

extern float g_screen_fade MACRO_ADDR;
extern int g_screen_flash_alpha MACRO_ADDR;
extern HeroMobyDefault g_hero_moby_default;
extern int g_packet_buffer_size MACRO_ADDR;
extern LoaderMemory g_loader_memory;
extern ScenePlaybackState g_scene_playback_state;
extern int g_current_map_index MACRO_ADDR;
extern int g_is_pal_video MACRO_ADDR;
extern int g_small_data_value MACRO_ADDR;

/* Opens the list: rebases its range on the loaded block and, for the current program, lays
   out the first page (80 or 96 rows a page). */
/* Starts the scene list: sets up its memory block and loads the first page of data. */
void scene_init_list(int level)
{
    HeroMobyDefault *menu = &g_hero_moby_default;
    short none = -1;
    int base;

    g_screen_fade = 1.0f;
    g_screen_flash_alpha = 0;
    menu->mode = 0;
    menu->frame = none;
    gfx_select_packet_buffer_setup();
    base = g_packet_buffer_size - 0x60000;
    g_scene_playback_state.start = g_loader_memory.start + base;
    g_scene_playback_state.destination = g_loader_memory.end + base;
    g_packet_buffer_size = base;
    if (g_current_map_index == level) {
        level_transition_scene_start(3);
        level = g_is_pal_video ? 0x50 : 0x60;
        g_scene_playback_state.frame = 0;
        g_scene_playback_state.chunk = g_scene_playback_state.frame / level;
        load_select_segment_update_world(g_scene_playback_state.chunk);
        g_scene_playback_state.tick = g_scene_playback_state.frame % level;
    } else {
        MemcardSave(0, level);
        g_small_data_value = level;
        menu->mode = 1;
        menu->frame = none;
    }
}

extern unsigned int g_equipment_bits __attribute__((sda));
extern void ship_spawn_engine_flame(void *, int, int);

/* Draws the ship engine flames, three of them or just one depending on a game setting. */
void ship_draw_engine_flames(void *object)
{
    int count = ((g_equipment_bits >> 4) & 1) ? 3 : 1;
    int index;
    for (index = 0; index < count; index++)
        ship_spawn_engine_flame(object, index, 0);
}

extern char *g_screen_height __attribute__((sda));
extern unsigned long long g_fade_strip_packet __attribute__((sda));

/* Draws a fading overlay strip across the screen with the given see-through amount. */
void hud_draw_planet_name(int alpha)
{
    unsigned long long color;
    unsigned long long packet;
    char *dst;

    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(128) | GS_FAIL_COLOUR_AND_ALPHA | GS_DEPTH_ALWAYS);
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    color = (alpha << 24) | 0x00808080;
    packet = g_fade_strip_packet;
    dst = g_screen_height;
    DrawTexturedQuad(0x20, dst - 0x58, 0x100, 0x20, 0, 0, 0x100, 0x20, color, packet);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}

extern short g_transition_mode;
extern int g_draw_enable_mask __attribute__((sda));
extern void gfx_render_frame_all_layers(void);
extern void transition_render_scene(void);

/* Draws the background of the transition screen for the current transition type. */
void transition_draw_background(void)
{
    switch (g_transition_mode) {
    case 0:
    case 3:
        gfx_render_frame_all_layers();
        break;
    case 1:
        g_draw_enable_mask = DRAW_GAME_SCENE;
        RenderFrame();
        break;
    case 2:
        transition_render_scene();
        break;
    }
}

extern void snd_BankLoadFromEE_CB(void *, void (*)(int, long), long long);
extern int sceGsSyncV(int);
extern void snd_store_result(int, long);

/* Starts a background load and waits until it reports back. */
void load_run_async_and_wait(void *arg, int *status) {
    *status = -1;
    snd_BankLoadFromEE_CB(arg, snd_store_result, (unsigned long long)(unsigned int)status);
    {
        int sentinel = -1;
        do {
            FlushCache(0);
            sceGsSyncV(0);
            snd_Pump();
        } while (*status == sentinel);
    }
}

/* g_scene_playback_state is declared above scene_init_list (List2E7090). */
extern DiscTable g_disc_table;

/* Loads the data for one chunk of the current scene. */
int scene_load_chunk_data(int index)
{
    DiscTable *table = &g_disc_table;
    int row = g_scene_playback_state.selected * sizeof(DiscScene);
    int destination = g_scene_playback_state.destination;
    int base = (int)table->scenes[0].chunks;
    int first = *(int *)((index << 2) + row + base);
    int count = *(int *)(((index + 1) << 2) + row + base) - first;
    if (count > 0) {
        load_start_disc_read(destination, first + table->scene_base, count);
        snd_pump_music_and_disc_read(0);
    }
    return 1;
}

/* selects the level data bank when the resident context is in state 9 */
void level_select_data_bank(void) {
 s32 index=-1;
 if(g_data_bank_context.state==9) index=1;
 if(index!=-1) {
  g_data_bank_context.current=g_data_bank_object;
  *(s32 *)(g_data_bank_object+0x68)=g_data_bank_context.bank[index];
 }
}
