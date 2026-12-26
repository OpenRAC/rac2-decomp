#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

/* math_is_value_within_step_pal, the PAL copy of math_is_value_within_step: the same C, where the field at 0x4C becomes 0.6f. */

extern float math_round_to_decimal_places(int, float);

/* Tells whether the moby's animation value has reached the threshold, but is less than one step past it (PAL: step is 0.6). */
int math_is_value_within_step_pal(Moby *object, float threshold)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(object));
    float difference = current - threshold;
    float step = math_round_to_decimal_places(4, object->anim_speed * 0.6f);
    if (threshold <= current)
        return difference < step;
    return 0;
}
