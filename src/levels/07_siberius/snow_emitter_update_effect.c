#include "common.h"
#include "globals/scene_playback_state.h"
#include "game/math.h"
#include "vector_math.h"
#include "enums/level.h"
#include "globals/followed_points_state.h"

#include "structs/moby.h"

extern char *g_snowfall_moby __attribute__((sda));

extern int table_run_entry_by_index(int offset, int a1, char *a2, void *a3, int a4, float f12);

/* Moves the snowfall effect along with a path rider: samples a path (index at pvars +0x14 of the
   snowfall object) 45 units past `path_distance` (probably wrapped at 1000) and hands that point
   to the emitter data at pvars +0x20. */
void snow_emitter_update_effect(float path_distance) {
    char *pvars = ((Moby *)g_snowfall_moby)->pvars;
    int sample_pos;

    table_run_entry_by_index(*(int *)(pvars + 0x14), 1, pvars + 0x50, &sample_pos, 0, fast_fmod(path_distance + 45.0f, 1000.0f));
    euler_rotation_basis(pvars + 0x20, &sample_pos);
}

extern int g_current_map_index;

/* The engine's VU0 pair: two doubles, sixteen bytes. */
typedef struct {
    double x;
    double y;
} Vec2;

extern ScenePlaybackState g_scene_playback_state_l07;

/* The matrix the level object points at. */
typedef struct {
    u8 pad00[0x20];
    Vec2 m[4];
    u8 pad60[0x08];
    s32 f68;
} L07Mat;

extern L07Mat g_followed_points_matrix;

/* The four records the engine reads through $gp. */
extern int g_followed_point_vec __attribute__((sda));

/* The object the level object names. */

/* Places four marker points around the level object, scaled and turned to match the object it follows. */
void moby_build_followed_points(void) {
    Vec2 mat[3];
    Vec2 buf[3];
    Moby *obj;
    int idx;
    f32 scale;
    Vec2 *p;
    Vec2 *q;
    int i;

    if (g_current_map_index != LEVEL_SIBERIUS)
        return;

    obj = 0;
    idx = -1;
    switch (g_scene_playback_state_l07.selected) {
    case 2:
        obj = (void *)g_scene_playback_state_l07.objects[4];
        idx = 2;
        break;
    case 3:
        obj = (void *)g_scene_playback_state_l07.objects[4];
        idx = 2;
        break;
    }
    if (idx != -1 && obj != 0) {
        if ((s32)g_scene_playback_state_l07.objects[idx] != 0) {
            g_scene_playback_state_l07.capture = &g_followed_points_matrix;
            p = g_followed_points_matrix.m;
            q = (Vec2 *)&g_followed_point_vec;

            vec_fast_to_int_helper((u8 *)obj->cur_frame_data + 0x10, buf);
            quaternion_to_rotation_basis(buf, mat);
            scale = obj->scale / obj->pclass->scale;

            for (i = 0; i < 4; i++) {
                matrix_mul_vec3(p, q, mat);
                FastVecScale(p, p, scale);
                FastVecAdd(p, p, (Vec2 *)obj->position);
                p++;
                q++;
            }

            ((L07Mat *)(void *)g_scene_playback_state_l07.capture)->f68 = (s32)g_scene_playback_state_l07.objects[idx];
        }
    }
    if (g_scene_playback_state_l07.selected == 2) {
        if (g_scene_playback_state_l07.frame >= 0x62D)
            g_scene_playback_state_l07.capture = 0;
    }
    if (g_scene_playback_state_l07.selected == 3) {
        if (g_scene_playback_state_l07.frame < 0x50)
            g_scene_playback_state_l07.capture = 0;
    }
}
