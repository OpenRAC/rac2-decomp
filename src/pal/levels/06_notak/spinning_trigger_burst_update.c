#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "pvars/spinning_trigger.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"

extern void part_spawn_masked_debris_pal(char *, int, char *, float, float, float, float, int);

/* A rotating trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. */
void spinning_trigger_burst_update_pal(Moby *obj)
{
    int stateId = obj->state;
    SpinningTriggerVars *vars = obj->pvars;
    float vec[4];
    Impact *hit;
    Moby *hitMoby;

    switch (stateId) {
    case 0:
        vars->state_id = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        mat_apply_offset_to_object(obj, 0.0f, 0.0f, -(vars->spin_speed * PAL_SPEED(DEG_PER_SEC(1))));
        hit = moby_get_hit(obj, 0x4010000, 0);
        if (hit != 0) {
            hitMoby = hit->source;
            if (hitMoby != 0 && hitMoby->oclass == MOBY_CLASS_BREAKABLE_MACHINE) {
                vars->state_id = stateId;
            }
            moby_set_state(obj, 2, -1);
        }
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(VecQuad *)vec = 0;
        if (vars->state_id != 0) {
            vec[0] = -PAL_SPEED(PER_SEC(10));
        } else {
            vec[0] = PAL_SPEED(PER_SEC(10));
        }
        part_spawn_masked_debris_pal(obj, 0x1FE, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        break;
    }
}
