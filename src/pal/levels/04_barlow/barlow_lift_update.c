#include "common.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/barlow_lift.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"

/* Counts the object's state up, easing its timer down while it is over the
   limit, and hands the level's recorder the object's channel when it runs out. */
void barlow_lift_update_pal(Moby *moby) {
    BarlowLiftVars *vars = moby->pvars;

    if (moby->state == 0)
        moby->state = 1;
    if (moby->state == 2) {
        f32 height = moby->position[2];
        if (height >= 30.0f)
            moby->position[2] = height - PAL_SPEED(PER_SEC(17));
        if (moby->position[2] < 30.0f)
            moby->state = 4;
    }
    if (moby->state == 3) {
        math_spring_float_to_goal(&moby->position[2], (f32 *)vars, 55.0f,
                      0.012f, PAL_ACCEL(PER_SEC_SQ(50)),
                      PAL_SPEED(PER_SEC(27)));
        if (55.0f <= moby->position[2]) {
            PlayMobySound(0, 0, moby);
            vars->unk_04 = 0;
            moby->state = 1;
        }
    }
}
