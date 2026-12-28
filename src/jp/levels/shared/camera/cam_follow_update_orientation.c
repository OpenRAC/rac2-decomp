#include "common.h"
#include "structs/cuboid.h"
#include "structs/collision.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "game/collision.h"

extern CameraSystem g_camera_l00;

/* Sets two camera speed values, skipping any that are zero. */
void follow_camera_set_up_spring_jp(float first, float second)
{
    Camera *camera = g_camera_l00.current;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraTarget *block = &state->target;

        if (first != 0.0f) {
            block->up_stiffness = first;
        }
        if (second != 0.0f) {
            block->up_damping = second;
        }
    }
}
