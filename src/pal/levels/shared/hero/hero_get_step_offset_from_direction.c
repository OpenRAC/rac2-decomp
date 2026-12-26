#include "common.h"
#include "game/hero.h"

/* The offset that goes with the state hero_classify_input_direction reports: none in state 2, 12 otherwise.
 * The zeroing block sits out of line, which -frac2-keep-block-order preserves; the delay-slot
 * pass then absorbs it into the branch-likely slot and the jump around it disappears. */
int hero_get_step_offset_from_direction_pal(void)
{
    int r = 10;
    int x = hero_classify_input_direction();

    goto test;
zero:
    r = 0;
    goto done;
test:
    if (x == 2)
        goto zero;
done:
    return r;
}
