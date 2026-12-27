#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/ui.h"
#include "globals/ship_trail_state.h"

/* Fires the Oozla intro once the level's mode and counter allow it. */

extern int g_level_group_index;

extern char g_ship_trail_mesh[];

extern int g_ship_trail_constants __attribute__((sda));

extern ScenePlaybackState g_scene_playback_state_l01;

/* Builds the ship's four trail slices for the level's current colour. */
void ship_build_trail_slices(void)
{
    int entry_index;
    Moby *moby;
    float scale;
    char *point;
    char *local_point;
    int i;

    if (g_level_group_index != 1)
        return;

    entry_index = -1;
    moby = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
    if (g_scene_playback_state_l01.selected == 3)
        entry_index = 1;
    if (entry_index != -1 && moby != 0) {
        if ((s32 *)g_scene_playback_state_l01.objects[entry_index] != 0) {
            char *position = moby->position;
            char *matrix = moby->rot_rows;
            *(s32 *)&g_scene_playback_state_l01.capture = (int)g_ship_trail_mesh;
            point = (char *)g_ship_trail_mesh + 0x20;
            local_point = (char *)&g_ship_trail_constants;
            i = 3;
            scale = moby->scale / moby->pclass->scale;
            for (; i >= 0; i--) {
                matrix_mul_vec3(point, local_point, matrix);
                FastVecScale(point, point, scale);
                FastVecAdd(point, point, position);
                point += 0x10;
                local_point += 0x10;
            }
            *(int *)((s32)g_scene_playback_state_l01.capture + 0x68) = (s32 *)g_scene_playback_state_l01.objects[entry_index];
        }
    }
    if (g_scene_playback_state_l01.frame >= 0x5D7)
        *(s32 *)&g_scene_playback_state_l01.capture = 0;
}
