#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

/* math_is_value_within_half_step_us2, the USA v2.00 copy of math_is_value_within_step: the same C, where the 0x4C field becomes 0.5f. */
extern float math_round_to_decimal_places(int, float);

/* Tells whether the animation value has reached the threshold but is still within half a step of it (USA v2.00). */
int math_is_value_within_half_step_us2(Moby *object, float threshold)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(object));
    float difference = current - threshold;
    float step = math_round_to_decimal_places(4, object->anim_speed * 0.5f);
    if (threshold <= current)
        return difference < step;
    return 0;
}
