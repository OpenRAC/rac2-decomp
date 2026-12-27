#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
/* cam_follow_constrain_distance_pal, the PAL copy of cam_follow_constrain_distance: the same C, where wrap g_cam_follow_distance_margin (({e}) * 1.2f). */
#include "structs/pad.h"
#include "structs/hero.h"

extern float g_cam_follow_distance_margin __attribute__((sda));
extern float g_cam_follow_min_distance __attribute__((sda));

/* Clamps the camera distance to the hero: pulls the camera vector in when it would get longer
   or shorter than the allowed range; returns whether the vector was kept. */
int cam_follow_constrain_distance_pal(char *object, void *input, int constrained, int preserve)
{
    char *state = *(char **)(object + 0x70);
    char *vector = state + 0x160;
    FollowCameraCollision *controller = state + 0x1F0;
    char *transform = state + 0x60;
    float old_length = FastVecLength(vector);
    float length;
    float limit;
    FastVecSub(vector, input, state + 0xB0);
    if (controller->surface) {
        vec_scale_to_length(vector, vector, *(float *)(vector + 0x2C) - controller->pull_in);
        return preserve;
    }
    length = FastVecLength(vector);
    if (g_hero.vehicle_mode != HERO_AS_GIANT_CLANK) {
        if (math_fabs(g_pad_state.analog[RIGHT_X]) > 0.05f && preserve) {
            length -= ((g_cam_follow_distance_margin) * 1.2f);
            controller->pull_in_frames = 0x719;
        }
    }
    if (!constrained && g_hero.state.control_mode != HERO_MODE_FALL) {
        if (old_length < length) {
            FastVecScale(vector, vector, old_length / length);
            controller->pull_in = *(float *)(vector + 0x2C) - old_length;
            return preserve;
        }
    }
    limit = g_cam_follow_min_distance;
    if (length < limit) {
        if (length <= 0.0001f) {
            vec_scale_to_length(vector, *(char **)(transform + 0xC0) + 0xC0, -limit);
            length = g_cam_follow_min_distance;
        } else {
            FastVecScale(vector, vector, limit / length);
            length = g_cam_follow_min_distance;
        }
    }
    controller->pull_in = *(float *)(vector + 0x2C) - length;
    return 1;
}
