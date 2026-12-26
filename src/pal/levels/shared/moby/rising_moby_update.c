#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"

#include "pvars/rising_moby.h"
#include "structs/moby.h"

/* Updates a rising object (moby class 2401 or 3719). It grows in, plays an animation, then floats up to its top height and marks itself finished. (PAL: 50 Hz rise rates) */
void rising_moby_update_pal(Moby *object)
{
    RisingMobyVars *vars = object->pvars;
    switch (object->state) {
    case 0:
        object->scale = object->pclass->scale * 0.2f;
        vars->unk_5C |= 1;
        qcopy(vars->home, object->position);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (flag_is_third_pending_set(object) != 0)
            moby_set_state(object, 2, -1);
        break;
    case 2:
        object->position[2] = vars->height + vars->home[2];
        if (flag_is_third_pending_set(object) == 0) {
            object->position[2] = vars->height + vars->home[2];
            moby_set_state(object, 3, -1);
        }
        break;
    case 3:
        math_step_value_toward_target(&object->position[2], &vars->rise_velocity, vars->home[2] + 2.8f,
                     PAL_ACCEL(PER_SEC_SQ(1.5f)), PAL_ACCEL(PER_SEC_SQ(1.5f)),
                     0.060000002f);
        if (vars->home[2] + 2.8f <= object->position[2])
            object->flags |= MOBY_NO_UPDATE;
        break;
    }
}
