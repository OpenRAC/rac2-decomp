#include "common.h"
#include "game/render.h"
#include "globals/hero_moby_default.h"
#include "globals/scene_start_loader_ranges.h"
#include "globals/scene_start_playback_record.h"

extern HeroMobyDefault g_hero_moby_default;

extern float g_scene_start_screen_fade MACRO_ADDR;
extern int g_scene_start_buffer_size MACRO_ADDR;
extern int g_scene_start_buffer_base __attribute__((sda));

extern SceneStartLoaderRanges g_scene_start_loader_ranges;
extern SceneStartPlaybackRecord g_scene_start_playback_record;

extern void level_transition_scene_start_us2(int);

/* Starts a scene: resets the fade, sets up its memory block and marks the scene as running. */
void scene_init_playback_state_us2(void)
{
    int base;

    g_scene_start_screen_fade = 1.0f;
    g_hero_moby_default.mode = 0;
    g_hero_moby_default.frame = -1;
    gfx_select_packet_buffer_setup();

    base = g_scene_start_buffer_size - 0x60000;
    g_scene_start_playback_record.start_window = g_scene_start_loader_ranges.range_start + base;
    g_scene_start_playback_record.destination_window = g_scene_start_loader_ranges.range_end + base;
    g_scene_start_buffer_base = base;
    level_transition_scene_start_us2(3);
    g_scene_start_playback_record.frame = 1;
}
