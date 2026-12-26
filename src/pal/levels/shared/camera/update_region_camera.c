#include "common.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "enums/level.h"
#include "globals/moby_definition_entry.h"
#include "globals/camera_presets_a.h"

#include "structs/moby.h"
#include "structs/vector.h"
extern MobyDefinitionEntry *g_moby_definition_table;
extern char *g_moby_l04_pool;
extern int g_cam_follow_index __attribute__((sda));
extern int g_cam_prev_follow_index __attribute__((sda));
extern float g_cam_fov __attribute__((sda));
extern int g_cam_side_flip __attribute__((sda));
extern int g_cam_transition_flag __attribute__((sda));
extern int g_current_map_index;
extern CameraPresetsA g_camera_presets_a[], g_camera_presets_b[];
extern char ref_L04_0046CFB8_00[];
extern float g_projection_scale_float[];
extern void cam_init_follow_offset(void *, int);
extern void cam_look_at_player(void *);
extern void UpdatePlayerRelativeCameraPosition_pal(void *);

/* Pick the camera for the region the target moby stands in: entering one of
 * the definition's sixteen cuboids either switches to that region's fixed
 * preset or flips the follow side; outside every region the follow camera runs. */
void UpdateRegionCamera_pal(char *obj)
{
    char *definition = g_moby_definition_table[*(short *)(obj + 0x84)].definition;
    Moby *moby = g_moby_l04_pool + (*(int *)(definition + 0x60) << 8);
    int follow = 0;
    int i;
    float sine;

    if (moby->state == 3) {
        g_cam_follow_index = -1;
        for (i = 0; i < 16; i++) {
            if (*(int *)(definition + 0x20 + i * 4) != -1
                && IsPointInCuboid(moby->position, *(int *)(definition + 0x20 + i * 4)))
                g_cam_follow_index = i;
        }
        if (g_cam_follow_index == -1) {
            if (g_cam_prev_follow_index != -1) {
                if (g_cam_side_flip) g_cam_side_flip = 0;
                else g_cam_side_flip = 1;
                cam_init_follow_offset(obj, 1);
                sine = FastSin(0.56217057f);
                g_projection_scale_float[0] = sine / FastCos(0.56217057f);
                UpdateViewContext();
                g_cam_transition_flag = 0;
                g_cam_prev_follow_index = g_cam_follow_index;
            }
            follow = 1;
        } else {
            if (g_cam_follow_index != g_cam_prev_follow_index) {
                if (math_random_float_range(0, 1) < .65f) {
                    g_cam_transition_flag = 1;
                    if (g_current_map_index == LEVEL_BARLOW || (int)ref_L04_0046CFB8_00 == 40) {
                        CameraPresetsA *preset = &g_camera_presets_a[g_cam_follow_index];
                        qcopy(obj + 0x30, preset);
                        g_cam_fov = preset->fov;
                    } else {
                        CameraPresetsA *preset = &g_camera_presets_b[g_cam_follow_index];
                        qcopy(obj + 0x30, preset);
                        g_cam_fov = preset->fov;
                    }
                } else {
                    if (g_cam_side_flip) g_cam_side_flip = 0;
                    else g_cam_side_flip = 1;
                    cam_init_follow_offset(obj, 1);
                    g_cam_transition_flag = 0;
                }
                g_cam_prev_follow_index = g_cam_follow_index;
            }
            if (g_cam_transition_flag) {
                float half = g_cam_fov * .5f;
                float sine2 = FastSin(half);
                g_projection_scale_float[0] = sine2 / FastCos(half);
                UpdateViewContext();
                cam_look_at_player(obj);
            } else {
                follow = 1;
            }
        }
    } else {
        follow = moby->command != 0;
    }
    if (follow) {
        UpdatePlayerRelativeCameraPosition_pal(obj);
        cam_look_at_player(obj);
    }
}
