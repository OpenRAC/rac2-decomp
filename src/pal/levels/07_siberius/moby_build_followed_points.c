#include "common.h"
#include "globals/scene_playback_state.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "globals/followed_points_state.h"
extern int g_current_map_index;
typedef struct {
    double x;
    double y;
} Vec2;
extern ScenePlaybackState g_scene_playback_state_l07;
typedef struct {
    u8 pad00[0x20];
    Vec2 m[4];
    u8 pad60[0x08];
    s32 f68;
} L07Mat;
extern L07Mat g_followed_points_matrix;
extern int g_followed_point_vec __attribute__((sda));

/* Places four marker points around the level object, scaled and turned to match the object it follows. */
void moby_build_followed_points_pal(void) {
    Vec2 rotation[3];
    Vec2 quat[3];
    Moby *followed_obj;
    int slot_index;
    f32 scale;
    Vec2 *point;
    Vec2 *base_point;
    int i;

    if (g_current_map_index != LEVEL_SIBERIUS)
        return;

    followed_obj = 0;
    slot_index = -1;
    switch (g_scene_playback_state_l07.selected) {
    case 2:
        followed_obj = (void *)g_scene_playback_state_l07.objects[4];
        slot_index = 2;
        break;
    case 3:
        followed_obj = (void *)g_scene_playback_state_l07.objects[4];
        slot_index = 2;
        break;
    }
    if (slot_index != -1 && followed_obj != 0) {
        if ((s32)g_scene_playback_state_l07.objects[slot_index] != 0) {
            g_scene_playback_state_l07.capture = &g_followed_points_matrix;
            point = g_followed_points_matrix.m;
            base_point = (Vec2 *)&g_followed_point_vec;

            vec_fast_to_int_helper((u8 *)followed_obj->cur_frame_data + 0x10, quat);
            quaternion_to_rotation_basis(quat, rotation);
            scale = followed_obj->scale / followed_obj->pclass->scale;

            for (i = 0; i < 4; i++) {
                matrix_mul_vec3(point, base_point, rotation);
                FastVecScale(point, point, scale);
                FastVecAdd(point, point, (Vec2 *)((u8 *)followed_obj + 0x10));
                point++;
                base_point++;
            }

            ((L07Mat *)(void *)g_scene_playback_state_l07.capture)->f68 = (s32)g_scene_playback_state_l07.objects[slot_index];
        }
    }
    if (g_scene_playback_state_l07.selected == 2) {
        if (g_scene_playback_state_l07.frame >= 0x526)
            g_scene_playback_state_l07.capture = 0;
    }
    if (g_scene_playback_state_l07.selected == 3) {
        if (g_scene_playback_state_l07.frame < 0x43)
            g_scene_playback_state_l07.capture = 0;
    }
}
