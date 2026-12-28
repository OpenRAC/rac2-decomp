#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

/* The Japanese copy of moby_anim_passes. */
extern float math_round_to_decimal_places(int, float);

int moby_anim_passes_jp(Moby *moby, float mark)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(moby));
    float overshoot = current - mark;
    float step = math_round_to_decimal_places(4, moby->anim_speed * 0.5f);
    if (mark <= current)
        return overshoot < step;
    return 0;
}
