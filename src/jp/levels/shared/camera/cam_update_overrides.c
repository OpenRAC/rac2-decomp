#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "structs/pad.h"
#include "structs/cam_override.h"
#include "game/camera.h"
#include "vector_math.h"
#include "game/math.h"
extern void follow_camera_set_up_spring_jp(float first, float second);
extern int cam_update_overrides_jp(void);

/* Camera override selector: expires timed records, picks the highest
 * priority active one and applies its settings. -O2 -G8 (27 places). */

extern CamOverride g_cam_override_slots_l00[32];
#define SLOT(i) (&g_cam_override_slots_l00[i])
extern int g_cam_override_selected_slot __attribute__((sda));
extern void level_set_flag_any(void);

/* Each frame, picks the highest-priority camera override, applies its settings to the camera and returns its slot (or -1 if none). */
int cam_update_overrides_jp(void)
{
    int i;
    int priority = -1;
    int selected = -1;

    for (i = 0; i < 32; ++i) {
        CamOverride *scan = SLOT(i);
        if (scan->active != 0) {
            if (scan->ticks_left != 0 && --scan->ticks_left == 0) {
                cam_end_override(scan);
            } else if (scan->priority > priority) {
                priority = scan->priority;
                selected = i;
            }
        }
    }
    if (selected >= 0 && g_cam_override_selected_slot >= 0 && selected != g_cam_override_selected_slot &&
        SLOT(g_cam_override_selected_slot)->fov >= 0.0f &&
        SLOT(selected)->fov < 0.0f)
        cam_set_fov(0, CAM_FOV_SPRING, CAM_DEFAULT_FOV, 0.005f, 0.2f, 0.0f);
    g_cam_override_selected_slot = selected;
    if (selected >= 0) {

    if (SLOT(selected)->dist >= 0.0f) {
        follow_camera_set_distance(0, SLOT(selected)->dist, 0.001f);
        if (SLOT(selected)->dist < 4.64f ||
            SLOT(selected)->dist > 6.0f)
            follow_camera_no_pull_back();
    }
    if (SLOT(selected)->height >= 0.0f)
        follow_camera_set_height(SLOT(selected)->height, 0.001f);
    if (SLOT(selected)->elv >= 0.0f)
        follow_camera_set_auto_pitch(SLOT(selected)->elv);
    if (SLOT(selected)->z_ofs >= 0.0f)
        follow_camera_set_look_height(0, SLOT(selected)->z_ofs, 0.005f);
    if (SLOT(selected)->slide_fac >= 0.0f)
        cam_set_slide_fac(SLOT(selected)->slide_fac);
    if (SLOT(selected)->disable_user_cam != 0)
        follow_camera_lock_stick();
    if (SLOT(selected)->set_level_flag != 0)
        level_set_flag_any();
    if (SLOT(selected)->strafe != 0) {
        follow_camera_no_pull_back();
        set_follow_camera_orbit_clamp_mode(0);
        follow_camera_start_slide();
        follow_camera_set_up_spring_jp(0.01f, 0.2f);
        follow_camera_set_lateral_spring(0.03f, 0.2f);
    }
    if (SLOT(selected)->slide != 0) {
        follow_camera_start_slide();
        follow_camera_set_lateral_spring(0.03f, 0.2f);
        follow_camera_set_up_spring_jp(0.0075f, 0.2f);
    }
    if (SLOT(selected)->fov >= 0.0f)
        cam_set_fov(0, CAM_FOV_SPRING, SLOT(selected)->fov, 0.005f, 0.2f, 0.0f);
    if ((float)SLOT(selected)->look_dir_lock > 0.0f)
        follow_camera_turn_to_direction_at(SLOT(selected)->dir.f,
                         IntToFloat(SLOT(selected)->turn_speed) * DEG(1), 0.0f);
    if ((float)SLOT(selected)->look_dir_release > 0.0f) {
        if (FastDecTimer(&SLOT(selected)->lock_timer) != 0)
            follow_camera_turn_to_direction_at(SLOT(selected)->dir.f,
                             IntToFloat(SLOT(selected)->turn_speed) * DEG(1), 0.0f);
        if (math_fabs(g_pad_state.analog[0]) > 0.01f ||
            math_fabs(g_pad_state.analog[1]) > 0.01f)
            SLOT(selected)->lock_timer = SLOT(selected)->lock_timer_default;
    }
    return selected;
    }
    return -1;
}
