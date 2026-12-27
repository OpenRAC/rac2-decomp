#include "common.h"
#include "pal_frames.h"
#include "pvars/hovering_object.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* moby_pick_evasive_anim_state_pal, the PAL copy of moby_pick_evasive_anim_state: the same C, where rename anim_start_blended becomes anim_start_blended_pal; scale func_002F3158(func_0031E808(135.0f, 225.0f)); rename func_002F1BE0 becomes FastDecTimer; rename func_0031E808 becomes math_random_float_range; rename func_0031E3C0 becomes anim_start_blended_pal; rename func_002F3158 becomes FloatToInt. */


extern void anim_start_blended_pal(void *, int, int, int);
extern void anim_start_blended_pal(void *, int, int, int);

/* Plays one of nine resident messages, chosen by the sub-object's state word. */
/* True while the record's state byte still says 2. */
/* Copies the sub-object's byte 0x40 down to its byte 0x25. */
/* Advance the captured child's rising and settling states. */
/* True when the record is in state 1 and its sub-object holds a cleared origin. */
/* Rebuilds the sub-object's frame from the record's own transform. */
/* One setup pass, then the five body passes of the resident effect. */
/* Restarts the record's resident effect once it has settled, picking the
   variant by the resident query and the record's own byte 0x43. */
/* Picks the evasive state the object should take while the resident timer runs. */
void moby_pick_evasive_anim_state_pal(u8 *object) {
    Moby *self = object;
    HoveringObjectVars *vars = self->pvars;
    int nextMode;

    if (FastDecTimer(&vars->turn_delay) == 0)
        return;
    if (vars->is_idle != 0 || math_random_float_range(0.0f, 1.0f) < 0.8f) {
        if (self->seq != 1)
            nextMode = 1;
        else
            nextMode = 2;
        if (self->next_seq != nextMode)
            anim_start_blended_pal(self, nextMode, 0, 0x19);
    } else {
        if (self->next_seq != 0)
            anim_start_blended_pal(self, 0, 0, 0x19);
    }
    vars->turn_delay = PAL_FRAMES(FloatToInt(math_random_float_range(135.0f, 225.0f)));
}
