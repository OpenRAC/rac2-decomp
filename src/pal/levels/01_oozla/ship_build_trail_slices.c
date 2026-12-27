#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/ui.h"
#include "globals/ship_trail_state.h"

extern int g_level_group_index;
extern char g_ship_trail_mesh[];
extern int g_ship_trail_constants __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l01;

/* Builds the ship's four trail slices for the level's current colour. */
void ship_build_trail_slices_pal(void)
{
    int index;
    Moby *obj;
    float scale;
    char *vertex;
    char *constants;
    int i;

    if (g_level_group_index != 1)
        return;

    index = -1;
    obj = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
    if (g_scene_playback_state_l01.selected == 3)
        index = 1;
    if (index != -1 && obj != 0) {
        if ((s32 *)g_scene_playback_state_l01.objects[index] != 0) {
            char *position = obj->position;
            char *matrix = obj->rot_rows;
            *(s32 *)&g_scene_playback_state_l01.capture = (int)g_ship_trail_mesh;
            vertex = (char *)g_ship_trail_mesh + 0x20;
            constants = (char *)&g_ship_trail_constants;
            i = 3;
            scale = obj->scale / obj->pclass->scale;
            for (; i >= 0; i--) {
                matrix_mul_vec3(vertex, constants, matrix);
                FastVecScale(vertex, vertex, scale);
                FastVecAdd(vertex, vertex, position);
                vertex += 0x10;
                constants += 0x10;
            }
            *(int *)((s32)g_scene_playback_state_l01.capture + 0x68) = (s32 *)g_scene_playback_state_l01.objects[index];
        }
    }
    if (g_scene_playback_state_l01.frame >= 0x4DE)
        *(s32 *)&g_scene_playback_state_l01.capture = 0;
}
