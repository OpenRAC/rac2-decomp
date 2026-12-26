#include "common.h"
#include "pal_units.h"
#include "pvars/bobbing_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"


/* Makes the object bob out and back along its direction in a smooth wave, restarting its sound each cycle (PAL: 50 Hz step sizes). */
void bobbing_l11_platform_update_pal(Moby *object) {
    float movement[4];
    BobbingPlatformVars *vars = object->pvars;
    if (vars == 0) {
        DeleteMoby(object);
        return;
    }
    switch (object->state) {
    case 0:
        PlayMobySound(0, 0, (char *)object);
        object->state = 2;
        vars->phase = PI;
        vars->pause_phase = 0;
        vec_copy(vars->position, object->position);
        /* Continue the first half of the oscillation immediately. */
    case 2:
        vars->pause_phase += PAL_SPEED(PER_SEC(DEG(170)));
        vars->phase = FastAddRotations(vars->phase, PAL_SPEED(PER_SEC(DEG(170))));
        if (vars->pause_phase >= PI) {
            object->state = 4;
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(vars->phase) + 1.0f);
            FastVecAdd(object->position, movement, vars->position);
        }
        break;
    case 4:
        vars->pause_phase += PAL_SPEED(PER_SEC(DEG(90)));
        vars->phase = FastAddRotations(vars->phase, PAL_SPEED(PER_SEC(DEG(90))));
        if (vars->pause_phase >= (2 * PI)) {
            PlayMobySound(0, 0, (char *)object);
            object->state = 2;
            vars->phase = PI;
            vars->pause_phase = 0;
            vec_copy(object->position, vars->position);
        } else {
            vec_scale_to_length(movement, object->rot_rows, FastCos(vars->phase) + 1.0f);
            FastVecAdd(object->position, movement, vars->position);
        }
        break;
    }
}
