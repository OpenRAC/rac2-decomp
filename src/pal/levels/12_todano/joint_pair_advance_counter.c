#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/text.h"
#include "game/math.h"

#include "pvars/space_tourist.h"
#include "structs/moby.h"
extern void gfx_update_color_fade_pal(void *arg0, void *arg1);

/* Re-arms the measured two-slot primitive after the counter step. */
void joint_pair_advance_counter_pal(Moby *object) {
    SpaceTouristVars *state = object->pvars;
    u16 counter;

    gfx_update_color_fade_pal(object, &state->fade);
    joint_turn_update(object, &state->joint1_turn, 1, 0.0432f, PAL_ACCEL(0.3f));
    joint_turn_update(object, &state->joint0_turn, 0, 0.0432f, PAL_ACCEL(0.3f));
    counter = object->state_time;
    if (counter <= 0xFFFE)
        object->state_time = counter + 1;
}
