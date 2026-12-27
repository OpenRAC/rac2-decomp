#include "common.h"
#include "globals/scene_playback_state.h"
#include "vector_math.h"
#include "game/ui.h"
#include "enums/level.h"
#include "structs/moby.h"

extern int g_current_map_index;
extern char g_trail_slice_mesh[];
extern int g_trail_slice_source __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l12;

/* Builds the level's four trail slices for the mesh its state points at. */
void todano_build_trail_slice_meshes_pal(void)
{
    int index;
    Moby *obj;
    float scale;
    char *srcRow;
    int i;
    int rowOffset;

    if (g_current_map_index != LEVEL_TODANO)
        return;

    obj = 0;
    index = -1;
    if ((unsigned int)g_scene_playback_state_l12.selected < 2) {
        obj = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
        index = 2;
    }
    if (index != -1 && obj != 0) {
        if ((int *)g_scene_playback_state_l12.objects[index] != 0) {
            char *objPos = obj->position;
            char *objRot = obj->rot_rows;
            *(int *)&g_scene_playback_state_l12.capture = (int)g_trail_slice_mesh;
            srcRow = (char *)&g_trail_slice_source;
            rowOffset = 0x20;
            i = 3;
            scale = obj->scale / obj->pclass->scale;
            for (; i >= 0; i--) {
                matrix_mul_vec3((char *)((int)g_scene_playback_state_l12.capture + rowOffset), srcRow, objRot);
                FastVecScale((char *)((int)g_scene_playback_state_l12.capture + rowOffset),
                              (char *)((int)g_scene_playback_state_l12.capture + rowOffset), scale);
                FastVecAdd((char *)((int)g_scene_playback_state_l12.capture + rowOffset),
                              (char *)((int)g_scene_playback_state_l12.capture + rowOffset), objPos);
                rowOffset += 0x10;
                srcRow += 0x10;
            }
            *(int *)((int)g_scene_playback_state_l12.capture + 0x68) = (int *)g_scene_playback_state_l12.objects[index];
        }
    }
    if ((unsigned int)g_scene_playback_state_l12.selected == 0 && g_scene_playback_state_l12.frame >= 0x79F)
        *(int *)&g_scene_playback_state_l12.capture = 0;
    if ((unsigned int)g_scene_playback_state_l12.selected == 1 && g_scene_playback_state_l12.frame < 0x32)
        *(int *)&g_scene_playback_state_l12.capture = 0;
}
