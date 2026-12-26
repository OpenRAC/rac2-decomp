#include "common.h"
#include "game/hero.h"

/* The offset that goes with the state hero_classify_input_direction reports: none in state 2, 12 otherwise.
 * The zeroing block sits out of line, which -frac2-keep-block-order preserves; the delay-slot
 * pass then absorbs it into the branch-likely slot and the jump around it disappears. */
/* Gives the step size for the current input: 0 when the direction check says 2, otherwise 12. */
int hero_get_step_offset_from_direction(void)
{
    int result = 12;
    int direction = hero_classify_input_direction();

    goto test;
zero:
    result = 0;
    goto done;
test:
    if (direction == 2)
        goto zero;
done:
    return result;
}
