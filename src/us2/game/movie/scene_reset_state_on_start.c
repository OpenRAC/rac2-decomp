#include "common.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/save.h"
#include "globals/hero_moby_default.h"
#include "globals/scene_playback_state.h"
#include "structs/level_memory.h"
#include "structs/disc_table.h"

extern char g_hero_state_scene_view[];
extern char g_scene_music_state[];
extern short g_scene_reset_flag;
extern void level_transition_scene_start();

/* One-shot init: raises an int flag, forces a state word outside {6,7} to 5, runs three calls, then clears a 16-bit global. */
void scene_reset_state_on_start_us2(void)
{
    char *p = g_hero_state_scene_view;
    char *transition_data;
    unsigned short state_value;

    if (*(int *)(p + 0x24CC) <= 0) {
        *(int *)(p + 0x24CC) = 1;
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

extern void level_transition_scene_start_us2();
#define MACRO_ADDR __attribute__((section(".sdata")))
extern float g_black_fade MACRO_ADDR;
extern int g_white_fade MACRO_ADDR;
extern HeroMobyDefault g_hero_moby_default;
extern int g_packet_buffer_size MACRO_ADDR;
extern LevelMemory g_level_memory;
extern ScenePlaybackState g_scene_playback_state;
extern int g_current_map_index MACRO_ADDR;
extern int g_is_pal_video MACRO_ADDR;
extern int g_last_map_index MACRO_ADDR;

/* Opens the list: rebases its range on the loaded block and, for the current program, lays
   out the first page (80 or 96 rows a page). */
void scene_init_list_us2(int level)
{
    int base;

    g_black_fade = 1.0f;
    g_white_fade = 0;
    g_hero_moby_default.mode = 0;
    g_hero_moby_default.frame = -1;
    gfx_select_packet_buffer_setup();
    base = g_packet_buffer_size - 0x60000;
    g_scene_playback_state.start = g_level_memory.draw_lists[0] + base;
    g_scene_playback_state.destination = g_level_memory.draw_lists[1] + base;
    g_packet_buffer_size = base;
    if (g_current_map_index == level) {
        level_transition_scene_start_us2(3);
        level = g_is_pal_video ? 0x50 : 0x60;
        g_scene_playback_state.frame = 0;
        g_scene_playback_state.chunk = g_scene_playback_state.frame / level;
        load_select_segment_update_world(g_scene_playback_state.chunk);
        g_scene_playback_state.tick = g_scene_playback_state.frame % level;
    } else {
        MemcardSave(0, level);
        g_last_map_index = level;
        g_hero_moby_default.mode = 1;
        g_hero_moby_default.frame = -1;
    }
}
