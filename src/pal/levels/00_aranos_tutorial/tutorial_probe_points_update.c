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
    char temp[16];
    int low;
    int high;
    int which;
    int i;
    int n;
    Moby *found;
    char *out;

    if (g_current_map_index[0] != LEVEL_ARANOS_TUTORIAL)
        return;

    low = -1;
    high = 9999;
    which = 0;
    if (g_scene_playback_state_l00.selected == 0) {
        low = 183;
        high = 308;
        which = 1;
    }
    if (low == -1)
        return;

    if (g_scene_playback_state_l00.frame >= low && g_scene_playback_state_l00.frame <= high) {
        g_scene_playback_state_l00.capture = g_tutorial_probe_out_a;

        found = 0;
        for (i = 0; i < g_scene_playback_state_l00.count; i++) {
            Moby *obj = (void *)g_scene_playback_state_l00.objects[i];

            if (obj->oclass == MOBY_CLASS_PLAYER_SHIP) {
                found = obj;
                break;
            }
        }

        if (found) {
            char *matrix;

            out = g_tutorial_probe_out_b;
            matrix = (char *)found->rot_rows[0];
            for (n = 0; n < 4; n++) {
                matrix_mul_vec3(out, g_tutorial_probe_points + n * 16, matrix);
                FastVecAdd(out, out, found->position);
                FastVecSub(temp, g_camera_l00.pos, out);
                vec_scale_to_length(temp, temp, 0.15f);
                FastVecAdd(out, out, temp);
                out += 16;
            }
        }
        *(char **)(g_scene_playback_state_l00.capture + 0x68) = g_scene_playback_state_l00.objects[which];
    } else {
        g_scene_playback_state_l00.capture = 0;
    }
}
