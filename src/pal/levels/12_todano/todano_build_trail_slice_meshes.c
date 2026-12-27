#include "common.h"
#include "globals/scene_playback_state.h"
#include "vector_math.h"
#include "game/ui.h"
#include "enums/level.h"
extern int g_current_map_index;
extern char g_trail_slice_mesh[];
extern int g_trail_slice_source __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l12;

/* Builds the level's four trail slices for the mesh its state points at. */
void todano_build_trail_slice_meshes_pal(void)
{
    int index;
    void *screen;
    float mesh_scale;
    char *source;
    int i;
    int offset;

    if (g_current_map_index != LEVEL_TODANO)
        return;

    screen = 0;
    index = -1;
    if ((unsigned int)g_scene_playback_state_l12.selected < 2) {
        screen = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
        index = 2;
    }
    if (index != -1 && screen != 0) {
        if ((int *)g_scene_playback_state_l12.objects[index] != 0) {
            char *position = screen + 0x10;
            char *basis = screen + 0xC0;
            *(int *)&g_scene_playback_state_l12.capture = (int)g_trail_slice_mesh;
            source = (char *)&g_trail_slice_source;
            offset = 0x20;
            i = 3;
            mesh_scale = *(float *)(screen + 0x2C) / *(float *)(*(int *)(screen + 0x24) + 0x24);
            for (; i >= 0; i--) {
                matrix_mul_vec3((char *)((int)g_scene_playback_state_l12.capture + offset), source, basis);
                FastVecScale((char *)((int)g_scene_playback_state_l12.capture + offset),
                              (char *)((int)g_scene_playback_state_l12.capture + offset), mesh_scale);
                FastVecAdd((char *)((int)g_scene_playback_state_l12.capture + offset),
                              (char *)((int)g_scene_playback_state_l12.capture + offset), position);
                offset += 0x10;
                source += 0x10;
            }
            *(int *)((int)g_scene_playback_state_l12.capture + 0x68) = (int *)g_scene_playback_state_l12.objects[index];
        }
    }
    if ((unsigned int)g_scene_playback_state_l12.selected == 0 && g_scene_playback_state_l12.frame >= 0x79F)
        *(int *)&g_scene_playback_state_l12.capture = 0;
    if ((unsigned int)g_scene_playback_state_l12.selected == 1 && g_scene_playback_state_l12.frame < 0x32)
        *(int *)&g_scene_playback_state_l12.capture = 0;
}
