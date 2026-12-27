#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "enums/level.h"
#include "globals/scene_marker_state.h"
#include "structs/moby.h"

extern s32 g_current_map_index;
extern ScenePlaybackState g_scene_playback_state_l10;
extern u8 g_scene_target_data[];
extern u8 g_scene_marker_dest[];
extern u8 g_scene_marker_data[64] __attribute__((sda));
extern CameraSystem g_camera_l10;

/* During the cutscene frames, moves the four scene markers onto the marker object and points the camera target at the scene object (PAL copy of hrugis_update_scene_markers). */
void hrugis_update_scene_markers_pal(void) {
    f32 tmp[4] __attribute__((aligned(16)));
    s32 low, high, slot, i, j;
    Moby *target;
    u8 *dst, *src;

    if (g_current_map_index != LEVEL_HRUGIS_CLOUD) {
        return;
    }
    low = -1;
    high = 9999;
    slot = 0;
    if (g_scene_playback_state_l10.selected == 1) {
        low = 1;
        high = 1033;
        slot = 3;
    } else if (g_scene_playback_state_l10.selected == 2) {
        low = 1;
        high = 333;
        slot = 3;
    }
    if (low == -1) {
        return;
    }
    if (g_scene_playback_state_l10.frame >= low && g_scene_playback_state_l10.frame <= high) {
        g_scene_playback_state_l10.capture = g_scene_target_data;
        target = 0;
        for (i = 0; i < g_scene_playback_state_l10.count; i++) {
            Moby *candidate = g_scene_playback_state_l10.objects[i];
            if (candidate->oclass == 0xD54 /* moby class 3412 */) {
                target = candidate;
                break;
            }
        }
        if (target) {
            dst = g_scene_marker_dest;
            src = g_scene_marker_data;
            for (j = 0; j < 4; j++) {
                u8 *point = dst + j * 16;
                matrix_mul_vec3(point, src + j * 16, target->rot_rows);
                FastVecAdd(point, point, target->position);
                FastVecSub(tmp, g_camera_l10.pos, point);
                vec_scale_to_length(tmp, tmp, 0.15f);
                FastVecAdd(point, point, tmp);
            }
        }
        ((Moby *)(u8 *)g_scene_playback_state_l10.capture)->pvars = g_scene_playback_state_l10.objects[slot];
    } else {
        g_scene_playback_state_l10.capture = 0;
    }
}
