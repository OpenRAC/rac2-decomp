#include "common.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "globals/view_params.h"

/* view_reset_fov_and_fog, v2.00's own: resets the view's field of view and fog, updates the
   view context, then resets the active camera. */
extern void cam_reset_active_position(void);

extern ViewParams g_view_params;

/* Resets the view's field of view and fog, updates the view context, then resets the active camera. */
void view_reset_fov_and_fog(void) {

    g_view_params.fog_near = 0.0f;
    g_view_params.fog_far = 524288.0f;
    g_view_params.fog_near_value = 255.0f;
    g_view_params.fog_far_value = 0.0f;
    g_view_params.fov = 0.62f;
    UpdateViewContext();
    cam_reset_active_position();
    update_camera_view_matrices();
}
