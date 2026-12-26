/* SpawnObjectParticle_pal, the PAL copy of SpawnObjectParticle: the same C, where wrap *(int *)(state + 0x50) PAL_FRAMES({e}); rewrap math_random_int_range(50, 60). */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/effect_record.h"
#include "pvars/thrown_burst.h"
#include "structs/moby.h"
#include "vector_math.h"


extern EffectRecord g_object_particles[300];

/* Claims a free particle for self: random life, grey colour, spin and size, at pos or, when
   pos[3] is -1, at a point on self's basis; counts it in self's state (+0x4C, +0x50).
   The EE ABI passes size in $f12 and pos in $a1 in either declaration order (callers
   declare (void *, void *, float)); this order copies pos last, as retail's $s3 shows. */
void SpawnObjectParticle_pal(Moby *self, float size, float *pos)
{
    float offset[4];
    EffectRecord *base = g_object_particles;
    ThrownBurstVars *state = self->pvars;
    EffectRecord *p;
    EffectRecord *record;
    int i, grey;

    for (i = 0; i < 300; i++) {
        p = &base[i];
        if (p->owner)
            continue;
        p->alpha = p->max_alpha = math_random_int_range(80, 200);
        record = p;
        grey = math_random_int_range(96, 128);
        p->color = p->start_color = grey + ((grey << 7) & 0xFF00) + ((grey << 14) & 0xFF0000);
        p->flags = state->burst_index % 2 + 1;
        p->timer = p->life = PAL_FRAMES(math_random_int_range(50, 60));
        p->size = size;
        p->turn = math_random_signed_float_range(180.0f, 720.0f) * PAL_SPEED(DEG_PER_SEC(1));
        p->angle = math_random_angle();
        p->owner = self;
        ++state->frames;
        if (pos[3] == -1.0f) {
            vec_clear_128(offset);
            offset[3] = 1.0f;
            offset[0] = -0.3f;
            matrix_mul_vec3(offset, offset, self->rot_rows);
            FastVecAdd(p, offset, self->position);
        } else {
            qcopy(record->position, pos);
        }
        p->position[0] += math_random_float_range(-0.015f, 0.015f);
        p->position[1] += math_random_float_range(-0.015f, 0.015f);
        p->position[2] += math_random_float_range(-0.015f, 0.015f);
        vec_clear_128(p->velocity);
        p->velocity[2] = math_random_float_range(0.01f, 0.015f);
        ++state->burst_index;
        break;
    }
}
