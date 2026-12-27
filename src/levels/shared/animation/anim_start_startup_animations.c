#include "common.h"
#include "globals/scene_playback_state.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "globals/tutorial_probe_context.h"

typedef struct {
    short id, animation;
    float scale;
} StartupEntry;
typedef struct { StartupEntry entries[13]; } StartupTable;

extern StartupTable g_startup_table;
extern unsigned char g_cheats __attribute__((section(".sdata")));
extern ScenePlaybackState g_scene_playback_state_l00;
extern unsigned char g_startup_anim_slots_l00[];
extern float g_startup_anim_param __attribute__((section(".sdata")));
extern int g_current_map_index __attribute__((section(".sdata")));

/* Starts the configured startup animation for eligible objects in the level. */
void anim_start_startup_animations(void)
{
    StartupTable table;
    int i;
    if (g_cheats) {
        table = g_startup_table;
        for (i = 0; i < g_scene_playback_state_l00.count; i++) {
            Moby *object = (void *)g_scene_playback_state_l00.objects[i];
            int j;
            if ((int)object->manips)
                continue;
            for (j = 0; table.entries[j].id; j++) {
                if (object->oclass == table.entries[j].id) {
                    float scale = table.entries[j].scale;
                    int k;
                    for (k = 0; k < 7; k++) {
                        if (!g_startup_anim_slots_l00[k * 64 + 1])
                            break;
                    }
                    if (k < 7) {
                        unsigned char *slot = g_startup_anim_slots_l00 + k * 64;
                        AttachManipulator(object, table.entries[j].animation, slot);
                        *(float *)(slot + 0x20) = scale;
                        *(float *)(slot + 0x24) = scale;
                        *(float *)(slot + 0x28) = scale;
                    }
                }
            }
        }
        if (g_current_map_index == LEVEL_NOTAK && g_scene_playback_state_l00.selected == 1)
            g_startup_anim_param = -0.25f;
    }
}
