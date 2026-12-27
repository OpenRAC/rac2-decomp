#include "common.h"
#include "structs/cam_override.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/camera.h"

/* Ends a camera override: the slot is free again, and the field of view goes back to normal if it had one. */
void cam_end_override(CamOverride *slot)
{
    slot->active = 0;
    if (slot->fov >= 0.0f)
        cam_set_fov(0, CAM_FOV_SPRING, CAM_DEFAULT_FOV, 0.005f, 0.2f, 0.0f);
}

extern CameraSystem g_camera_l00;
extern float g_fov_tangent_l00;

/* Sets up the field of view when a level begins. */
void cam_init_fov_l00(void) {
    CameraSystem *camera = &g_camera_l00;
    float fov = CAM_DEFAULT_FOV;
    float half = 0.56217057f;
    float sine, cosine;

    camera->fov_changes = 0;
    camera->fov_goal = fov;
    camera->fov = fov;
    sine = FastSin(half);
    cosine = FastCos(half);
    g_fov_tangent_l00 = sine / cosine;
    UpdateViewContext();
    camera->fov_stiffness = 0.005f;
    camera->fov_damping = 0.2f;
    camera->fov_velocity = 0.0f;
    camera->fov_max_step = 0.0f;
}
