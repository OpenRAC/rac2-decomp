#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

#include "pvars/rotating_trigger_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern void part_spawn_masked_debris_pal(char *, int, float *, unsigned char, float, float, float, float);

/* A trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. */
void rotating_trigger_burst_update_pal(Moby *moby)
{
    RotatingTriggerBurstVars *vars = moby->pvars;
    int state = moby->state;
    float impulse[4] __attribute__((aligned(16)));
    Impact *effect_slot;
    Moby *hit_moby;

    switch (state) {
    case 0:
        vars->state_id = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        mat_apply_offset_to_object(moby, 0.0f, 0.0f, 0.020943955f);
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
        *(VecQuad *)impulse = 0;
        if (vars->state_id != 0) {
            impulse[0] = -PAL_SPEED(PER_SEC(10));
        } else {
            impulse[0] = PAL_SPEED(PER_SEC(10));
        }
        matrix_mul_vec3(impulse, impulse, moby->rot_rows);
        part_spawn_masked_debris_pal(moby, 7, impulse, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, moby);
        DeleteMoby(moby);
        break;
    }
}
