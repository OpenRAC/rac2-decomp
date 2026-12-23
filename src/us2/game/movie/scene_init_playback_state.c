#include "include_asm.h"

#include "common.h"
typedef struct { char pad00[0x20]; short unk20; short unk22; } Sel52C00;
extern Sel52C00 g_hero_moby_default;
extern float g_scene_start_screen_fade MACRO_ADDR;
extern int g_scene_start_buffer_size MACRO_ADDR;
extern int g_scene_start_buffer_base __attribute__((sda));
typedef struct { char pad00[0x0C]; int unk0C; int unk10; } World;
typedef struct {
    char pad00[0x34];
    int unk34;
    char pad38[0x34];
    int unk6C;
    int unk70;
} State;
extern World g_scene_start_loader_ranges;
extern State g_scene_start_playback_record;
extern void gfx_select_packet_buffer_setup(void);
extern void level_transition_scene_start_us2(int);

/* Starts a scene: resets the fade, sets up its memory block and marks the scene as running (USA v2.00). */
void scene_init_playback_state_us2(void)
{
    int base;

    g_scene_start_screen_fade = 1.0f;
    g_hero_moby_default.unk20 = 0;
    g_hero_moby_default.unk22 = -1;
    gfx_select_packet_buffer_setup();

    base = g_scene_start_buffer_size - 0x60000;
    g_scene_start_playback_record.unk6C = g_scene_start_loader_ranges.unk0C + base;
    g_scene_start_playback_record.unk70 = g_scene_start_loader_ranges.unk10 + base;
    g_scene_start_buffer_base = base;
    level_transition_scene_start_us2(3);
    g_scene_start_playback_record.unk34 = 1;
}
