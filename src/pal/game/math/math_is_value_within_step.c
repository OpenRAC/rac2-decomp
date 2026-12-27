#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"

/* moby_anim_passes_pal, the PAL copy of moby_anim_passes: the same C, where the field at 0x4C becomes 0.6f. */

extern float math_round_to_decimal_places(int, float);

/* Tells whether the moby's animation value has reached the threshold, but is less than one step past it (PAL: step is 0.6). */
int moby_anim_passes_pal(Moby *moby, float mark)
{
    float current = math_round_to_decimal_places(4, moby_get_anim_value(moby));
    float overshoot = current - mark;
    float step = math_round_to_decimal_places(4, moby->anim_speed * 0.6f);
    if (mark <= current)
        return overshoot < step;
    return 0;
}
