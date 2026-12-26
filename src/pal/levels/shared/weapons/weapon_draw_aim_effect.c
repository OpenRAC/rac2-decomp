#include "common.h"
#include "structs/moby.h"
#include "structs/throw_target.h"

extern void part_draw_spinning_billboard_pair_pal(float scale, ThrowTarget *target,
                                    float *vector, int mode);

void weapon_draw_aim_effect_pal(Moby *owner)
{
    ThrowTarget *target = owner->pvars;
    if (target->will_hit) {
        part_draw_spinning_billboard_pair_pal(1.0f, target, target->normal, 0);
    }
}
