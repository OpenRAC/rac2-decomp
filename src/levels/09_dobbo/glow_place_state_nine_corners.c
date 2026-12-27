#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "enums/level.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/glow_context.h"

extern int g_current_map_index[] __attribute__((sda));
extern ScenePlaybackState g_scene_playback_state_l09;
extern char g_glow_dest_buffer[];
extern CameraSystem g_camera_l09 __attribute__((nosda));
extern float g_glow_rotation __attribute__((sda));
extern Vec4f g_glow_corner_vectors[4] __attribute__((sda));

/* While the level is in state 9, places four glow corners around the object, spun about Z and nudged by the camera. */
void glow_place_state_nine_corners(void) {
    char matrix[0x30] __attribute__((aligned(16)));
    Vec4f rotation, temp;
    int minimum, index, i;
    int maximum = 9999;
    char *object;
    if (g_current_map_index[0] != LEVEL_DOBBO)
        return;
    minimum = -1;
    index = 0;
    if (g_scene_playback_state_l09.selected == 3) {
        minimum = 1;
        index = 2;
    }
    object = g_scene_playback_state_l09.objects[3];
    if (minimum != -1) {
        if (g_scene_playback_state_l09.frame >= minimum && maximum >= g_scene_playback_state_l09.frame) {
            {
                g_scene_playback_state_l09.capture = g_glow_dest_buffer;
                qzero_nc(&rotation);
                rotation.z = g_glow_rotation;
                euler_rotation_basis(matrix, &rotation);
                for (i = 0; i < 4; i++) {
                    matrix_mul_vec3(g_scene_playback_state_l09.capture + 0x20 + i * 16, &g_glow_corner_vectors[i], matrix);
                    FastVecAdd(g_scene_playback_state_l09.capture + 0x20 + i * 16, g_scene_playback_state_l09.capture + 0x20 + i * 16, object + 0x10);
                    FastVecSub(&temp, g_camera_l09.pos, g_scene_playback_state_l09.capture + 0x20 + i * 16);
                    vec_scale_to_length(&temp, &temp, 0.05f);
                    FastVecAdd(g_scene_playback_state_l09.capture + 0x20 + i * 16, g_scene_playback_state_l09.capture + 0x20 + i * 16, &temp);
                }
                *(int *)(g_scene_playback_state_l09.capture + 0x68) = (s32)g_scene_playback_state_l09.objects[index];
            }
            return;
        }
        g_scene_playback_state_l09.capture = 0;
    }
}
