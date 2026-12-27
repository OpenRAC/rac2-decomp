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
void spinning_trigger_burst_update_pal(Moby *moby)
{
    int state = moby->state;
    SpinningTriggerVars *vars = moby->pvars;
    float vec[4];
    Impact *effect_slot;
    Moby *hit_moby;

    switch (state) {
    case 0:
        vars->state_id = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        mat_apply_offset_to_object(moby, 0.0f, 0.0f, -(vars->spin_speed * PAL_SPEED(DEG_PER_SEC(1))));
        effect_slot = moby_get_hit(moby, 0x4010000, 0);
        if (effect_slot != 0) {
            hit_moby = effect_slot->source;
            if (hit_moby != 0 && hit_moby->oclass == MOBY_CLASS_BREAKABLE_MACHINE) {
                vars->state_id = state;
            }
            moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(VecQuad *)vec = 0;
        if (vars->state_id != 0) {
            vec[0] = -PAL_SPEED(PER_SEC(10));
        } else {
            vec[0] = PAL_SPEED(PER_SEC(10));
        }
        part_spawn_masked_debris_pal(moby, 0x1FE, (char *)vec, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
        break;
    }
}
