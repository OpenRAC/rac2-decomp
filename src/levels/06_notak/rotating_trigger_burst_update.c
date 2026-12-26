#include "common.h"
#include "structs/impact.h"
#include "pvars/rotating_trigger_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"


extern void mat_apply_offset_to_object(void *, float, float, float);
extern void part_spawn_masked_debris(char *, int, float *, unsigned char, float, float, float, float);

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
        mat_apply_offset_to_object(obj, 0.0f, 0.0f, 0.017453296f);
        hit = moby_get_hit(obj, 0x4010000, 0);
        if (hit != 0) {
            hit_moby = hit->source;
            if (hit_moby != 0 && hit_moby->oclass == 0x12C4 /* moby class 4804 */) {
                vars->state_id = state_id;
            }
            moby_set_state(obj, 2, -1);
        }
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        *(VecQuad *)offset = 0;
        if (vars->state_id != 0) {
            offset[0] = -0.16666667f;
        } else {
            offset[0] = 0.16666667f;
        }
        matrix_mul_vec3(offset, offset, obj->rot_rows);
        part_spawn_masked_debris((char *)obj, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)obj);
        DeleteMoby(obj);
        break;
    }
}
