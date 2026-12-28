#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

extern float math_round_to_decimal_places(int, float);

/* Tells whether the animation value has reached the threshold but is still within half a step of it. */
int moby_anim_passes_l08_jp(Moby *object, float threshold)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(object));
    float difference = current - threshold;
    float step = math_round_to_decimal_places(4, object->anim_speed * 0.5f);
    if (threshold <= current)
        return difference < step;
    return 0;
}
