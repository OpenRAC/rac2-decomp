#include "common.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "globals/scene_marker_state.h"

extern s32 g_current_map_index;
extern SceneMarkerState g_scene_marker_state;
extern u8 g_scene_target_data[];
extern u8 g_scene_marker_dest[];
extern u8 g_scene_marker_data[64] __attribute__((sda));
extern u8 g_view_origin_vec[];

/* In the level 10 story scenes, finds the scene object and moves four marker points to
   sit around it. The scene ends when its frame runs out. */
void hrugis_update_scene_markers(void) {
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
    if (g_scene_marker_state.mode == 1) {
        low = 1;
        high = 1240;
        slot = 3;
    } else if (g_scene_marker_state.mode == 2) {
        low = 1;
        high = 400;
        slot = 3;
    }
    if (low == -1) {
        return;
    }
    if (g_scene_marker_state.frame >= low && g_scene_marker_state.frame <= high) {
        g_scene_marker_state.target = g_scene_target_data;
        target = 0;
        for (i = 0; i < g_scene_marker_state.count; i++) {
            Moby *candidate = g_scene_marker_state.objects[i];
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
                FastVecSub(tmp, g_view_origin_vec, point);
                vec_scale_to_length(tmp, tmp, 0.15f);
                FastVecAdd(point, point, tmp);
            }
        }
        ((Moby *)g_scene_marker_state.target)->pvars = g_scene_marker_state.objects[slot];
    } else {
        g_scene_marker_state.target = 0;
    }
}
