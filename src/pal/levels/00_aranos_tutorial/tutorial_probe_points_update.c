#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "enums/level.h"
#include "globals/tutorial_probe_context.h"

#include "structs/moby.h"
extern int g_current_map_index[] __attribute__((sda));
extern char g_tutorial_probe_points[64] SDATA(D_L00_001A93E0);
extern CameraSystem g_camera_l00;
extern ScenePlaybackState g_scene_playback_state_l00;
extern char g_tutorial_probe_out_a[];
extern char g_tutorial_probe_out_b[];

/* While the timer is in its window, builds four points around the 0xD54 moby and selects an object. */
void tutorial_probe_points_update_pal(void) {
    char offset_vec[16];
    int window_start;
    int window_end;
    int object_index;
    int i;
    int point_index;
    Moby *probe_moby;
    char *point_out;

    if (g_current_map_index[0] != LEVEL_ARANOS_TUTORIAL)
        return;

    window_start = -1;
    window_end = 9999;
    object_index = 0;
    if (g_scene_playback_state_l00.selected == 0) {
        window_start = 183;
        window_end = 308;
        object_index = 1;
    }
    if (window_start == -1)
        return;

    if (g_scene_playback_state_l00.frame >= window_start && g_scene_playback_state_l00.frame <= window_end) {
        g_scene_playback_state_l00.capture = g_tutorial_probe_out_a;

        probe_moby = 0;
        for (i = 0; i < g_scene_playback_state_l00.count; i++) {
            Moby *object = (void *)g_scene_playback_state_l00.objects[i];

            if (object->oclass == 0xD54) {
                probe_moby = object;
                break;
            }
        }

        if (probe_moby) {
            char *moby_matrix;

            point_out = g_tutorial_probe_out_b;
            moby_matrix = (char *)probe_moby->rot_rows[0];
            for (point_index = 0; point_index < 4; point_index++) {
                matrix_mul_vec3(point_out, g_tutorial_probe_points + point_index * 16, moby_matrix);
                FastVecAdd(point_out, point_out, probe_moby->position);
                FastVecSub(offset_vec, g_camera_l00.pos, point_out);
                vec_scale_to_length(offset_vec, offset_vec, 0.15f);
                FastVecAdd(point_out, point_out, offset_vec);
                point_out += 16;
            }
        }
        *(char **)(g_scene_playback_state_l00.capture + 0x68) = g_scene_playback_state_l00.objects[object_index];
    } else {
        g_scene_playback_state_l00.capture = 0;
    }
}
