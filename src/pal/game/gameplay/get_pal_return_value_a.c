#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern int g_pal_return_value_a __attribute__((sda));

/* Returns a PAL-only global value. */
int get_pal_return_value_a(void) {
    return g_pal_return_value_a;
}

/* Turns the moby toward a target point (with a wobble) and steps the controller (PAL). */
int moby_turn_toward_target_and_step_pal(Moby *self, float *target, float amount)
{
    MoveController *data = moby_get_controller(self);
    float angle;
    if ((char *)data == 0)
        return 8;
    angle = fast_arc_tan(target[0] - self->position[0],
                         target[1] - self->position[1]);
    angle = FastAddRotations(angle, amount);
    if (data->weave_angle != 0.0f) {
        angle = FastAddRotations(angle, data->weave_angle);
        if (FastDecTimer(&data->weave_timer)) {
            data->weave_angle = -data->weave_angle;
            data->weave_timer = math_random_int_range(data->weave_min_frames, data->weave_max_frames);
        }
    }
    return moby_step_controller(self, target, angle);
}

/* Steps the moby controller toward the moby's own position, using its field at 0xF8 (PAL). */
int moby_step_at_own_position_pal(Moby *moby) {
    return moby_step_controller(moby, moby->position, moby->rot[2]);
}
