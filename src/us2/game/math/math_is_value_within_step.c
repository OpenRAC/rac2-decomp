#include "common.h"
#include "structs/moby.h"

/* func_US2_002AF9C8, the USA v2.00 copy of func_002AEB60: the same C, where the 0x4C field becomes 0.5f. */
extern float moby_get_anim_value(void *);
extern float math_round_to_decimal_places(int, float);

int math_is_value_within_step_us2(Moby *object, float threshold)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(object));
    float difference = current - threshold;
    float step = math_round_to_decimal_places(4, object->anim_speed * 0.5f);
    if (threshold <= current)
        return difference < step;
    return 0;
}
