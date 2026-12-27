#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "pvars/rotating_trigger_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"


extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, unsigned char);

/* A trigger that waits to be hit, remembers if a certain object hit it, then bursts and removes itself. */
void rotating_trigger_burst_update(Moby *obj)
{
    RotatingTriggerBurstVars *vars = obj->pvars;
    int state_id = obj->state;
    float offset[4] __attribute__((aligned(16)));
    Impact *hit;
    Moby *hit_moby;

    switch (state_id) {
    case 0:
        vars->state_id = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        mat_apply_offset_to_object(obj, 0.0f, 0.0f, PER_SEC(DEG(60)));
        hit = moby_get_hit(obj, 0x4010000, 0);
        if (hit != 0) {
            hit_moby = hit->source;
            if (hit_moby != 0 && hit_moby->oclass == MOBY_CLASS_BREAKABLE_MACHINE) {
                vars->state_id = state_id;
            }
            moby_set_state(obj, 2, -1);
        }
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(VecQuad *)offset = 0;
        if (vars->state_id != 0) {
            offset[0] = -PER_SEC(10);
        } else {
            offset[0] = PER_SEC(10);
        }
        matrix_mul_vec3(offset, offset, obj->rot_rows);
        part_spawn_masked_debris(obj, 7, offset, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
        PlayMobySound(0, 0, obj);
        DeleteMoby(obj);
        break;
    }
}
