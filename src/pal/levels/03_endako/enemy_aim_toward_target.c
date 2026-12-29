#include "common.h"
#include "structs/moby_blocks.h"
#include "vector_math.h"
#include "game/math.h"


#include "structs/moby.h"
extern MoveController *moby_get_move_controller(char *a0);
extern int moby_move_to_target_temp_limits(char *a0, char *a1, float f12, char *a2, float turn_arg_a, float turn_arg_b);

/* Aim the record at the shape the caller found. */
int enemy_aim_toward_target_pal(Moby *self, float *target, char *third, float amount, float max_speed, float acceleration)
{
    MoveController *data = moby_get_move_controller(self);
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
    return moby_move_to_target_temp_limits(self, target, angle, third, max_speed, acceleration);
}
