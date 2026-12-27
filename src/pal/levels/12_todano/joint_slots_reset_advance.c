#include "common.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/text.h"
#include "game/math.h"

#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
extern void gfx_update_color_fade_pal(void *arg0, void *arg1);

/* Resets the measured slot state and re-arms the primitive. */
void joint_slots_reset_advance_pal(Moby *moby) {
    MutantSquirrelVars *vars = moby->pvars;
    u16 counter;

    gfx_update_color_fade_pal(moby, (u8 *)vars + 0x50);
    FastDecTimer(&vars->call_delay);
    FastDecTimer(&vars->idle_frames);
    counter = moby->state_time;
    if (counter <= 0xFFFE)
        moby->state_time = counter + 1;
    joint_turn_update(moby, &vars->joint1_turn, 1, 0.0432f, PAL_ACCEL(0.3f));
    joint_turn_update(moby, &vars->joint0_turn, 0, 0.0432f, PAL_ACCEL(0.3f));
}
