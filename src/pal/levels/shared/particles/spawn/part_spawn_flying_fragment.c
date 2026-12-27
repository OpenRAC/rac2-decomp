#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
/* part_spawn_flying_fragment_pal, the PAL copy of part_spawn_flying_fragment: the same C, where expr 0.016666668f becomes 0.020000001f; wrap math_random_float_range(60.0f, 120.0f) (({e}) * 5.0f + 2.0f) * 0.. */
#include "structs/moby.h"
#include "structs/vector.h"


/* Spawns one flying fragment copied from a source object. It sets size, lifetime, speed, spin and bounds, picking random values when the caller passes zeros (PAL: 50 Hz scaling). */
char *part_spawn_flying_fragment_pal(Moby *source, int kind, VecQuad *position, void *rotation,
                      int lifetime, int flags, VecQuad *velocity, VecQuad *spin,
                      VecQuad *bounds, float speed) {
    Vec4 value;
    Moby *moby = (unsigned char *)CreateMoby(kind);
    char *vars;
    float scale, angle, radial;
    if (moby) {
    scale = source->scale / source->pclass->scale;
    moby->scale = moby->pclass->scale * scale;
    moby->in_view = 1;
    moby->flags |= MOBY_OWN_MATRIX;
    vars = moby->pvars;
    moby->light = (long long)source->light;
    moby->state = 1;
    qcopy(moby->position, position);
    euler_rotation_basis(moby->rot_rows, rotation);
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x80;
    moby->collision = 0;
    if (!lifetime) *(int *)(vars + 0x30) = FloatToInt(((math_random_float_range(60.0f, 120.0f)) * 5.0f + 2.0f) * 0.16666667f);
    else *(int *)(vars + 0x30) = lifetime;
    *(int *)(vars + 0x34) = flags;
    if (*(float *)(vars + 0x38) == 0.0f)
        *(float *)(vars + 0x38) = math_random_float_range(10.0f, 15.0f) * 0.00040000002f;
    else *(float *)(vars + 0x38) = speed;
    if (FastVecLength(velocity) == 0.0f) {
        angle = math_random_angle();
        radial = math_random_float_range(2.0f, 4.0f) * (0.020000001f);
        value.f[0] = FastCos(angle) * radial;
        value.f[1] = FastSin(angle) * radial;
        value.f[2] = 0.0f;
        value.f[2] = math_random_float_range(5.0f, 8.0f) * (0.020000001f);
        qcopy(vars, &value);
    } else qcopy(vars, velocity);
    if (FastVecLength(spin) == 0.0f) {
        vec_random_direction(&value, PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(0.10471977f));
        qcopy(vars + 0x10, &value);
    } else qcopy(vars + 0x10, spin);
    if (FastVecLength(bounds) == 0.0f && ((float *)bounds)[3] == 0.0f) {
        qcopy(&value, moby->pclass->bsphere);
        {
            float bsphere_scale = moby->scale * 0.0009765625f;
            FastVecScale(&value, &value, bsphere_scale);
            value.f[3] *= bsphere_scale;
        }
        qcopy(vars + 0x20, &value);
    } else qcopy(vars + 0x20, bounds);
    refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
