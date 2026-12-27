#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

/* math_is_value_within_step_us2, the USA v2.00 copy of math_is_value_within_step: the same C, where the 0x4C field becomes 0.5f. */
extern float math_round_to_decimal_places(int, float);

int math_is_value_within_step_us2(Moby *moby, float mark)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(moby));
    float overshoot = current - mark;
    float step = math_round_to_decimal_places(4, moby->anim_speed * 0.5f);
    if (mark <= current)
        return overshoot < step;
    return 0;
}
