#include "common.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "vector_math.h"

extern float g_cam_follow_distance_margin __attribute__((sda));
extern float g_cam_follow_min_distance __attribute__((sda));

/* Keeps the camera at a good distance from the hero. It stops the camera from getting too close or jumping farther away. */
int cam_follow_constrain_distance(Camera *camera, void *input, int constrained, int preserve)
{
    FollowCameraState *state = camera->state_buf;
    FollowCameraOrbit *orbit = &state->orbit;
    FollowCameraCollision *controller = &state->collision;
    FollowCameraTarget *target = &state->target;
    float old_length = FastVecLength(orbit->offset);
    float length;
    float limit;
    FastVecSub(orbit->offset, input, state->target.origin);
    if (controller->surface) {
        vec_scale_to_length(orbit->offset, orbit->offset, orbit->distance - controller->pull_in);
        return preserve;
    }
    length = FastVecLength(orbit->offset);
    if (g_hero.vehicle_mode != HERO_AS_GIANT_CLANK) {
        if (math_fabs(g_pad_state.analog[RIGHT_X]) > 0.05f && preserve) {
            length -= g_cam_follow_distance_margin;
            controller->pull_in_frames = 0x884;
        }
    }
    if (!constrained && g_hero.state.control_mode != HERO_MODE_FALL) {
        if (old_length < length) {
            FastVecScale(orbit->offset, orbit->offset, old_length / length);
            controller->pull_in = orbit->distance - old_length;
            return preserve;
        }
    }
    limit = g_cam_follow_min_distance;
    if (length < limit) {
        if (length <= 0.0001f) {
            vec_scale_to_length(orbit->offset, target->moby->rot_rows, -limit);
            length = g_cam_follow_min_distance;
        } else {
            FastVecScale(orbit->offset, orbit->offset, limit / length);
            length = g_cam_follow_min_distance;
        }
    }
    controller->pull_in = orbit->distance - length;
    return 1;
}
