#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
/* debris_spawn_pal, the PAL copy of debris_spawn: the same C, where wrap math_random_float_range(60.0f, 120.0f) (({e}) * 5.0f + 2.0f) * 0.. */
#include "structs/moby.h"

/* Spawns a debris piece moby of the given kind at a position, with random velocity, spin and lifetime where none is given (PAL: 50 Hz timings). */
unsigned char *debris_spawn_pal(Moby *parent, int kind, void *position, void *rotation, int lifetime, int flags, void *velocity, void *spin, void *scale, float gravity, float width)
{
    float scratch[4];
    Moby *debris = CreateMoby(kind);
    unsigned char *debris_vars;
    float angle, speed;
    if (debris) {
        float ratio = parent->scale / parent->pclass->scale;
        debris->scale = debris->pclass->scale * ratio;
        debris->in_view = 1;
        debris->flags |= MOBY_OWN_MATRIX;
        debris_vars = debris->pvars;
        debris->light = parent->light;
        debris->state = 1;
        qcopy(debris->position, position);
        euler_rotation_basis(debris->rot_rows, rotation);
        debris->update_dist = 255;
        debris->draw_dist = 128;
        debris->collision = 0;
        if (lifetime == 0) *(short *)(debris_vars + 0x30) = FloatToInt(((math_random_float_range(60.0f, 120.0f)) * 5.0f + 2.0f) * 0.16666667f);
        else *(short *)(debris_vars + 0x30) = lifetime;
        *(int *)(debris_vars + 0x34) = flags;
        *(short *)(debris_vars + 0x32) = 0;
        if (*(float *)(debris_vars + 0x38) == 0.0f) *(float *)(debris_vars + 0x38) = math_random_float_range(10.0f, 15.0f) * PAL_ACCEL(PER_SEC_SQ(1));
        else *(float *)(debris_vars + 0x38) = gravity;
        if (width != 0.0f) {
            *(float *)(debris_vars + 0x3c) = width;
            *(int *)(debris_vars + 0x34) |= 4;
        }
        if (FastVecLength(velocity) == 0.0f) {
            angle = math_random_angle();
            speed = math_random_float_range(2.0f, 4.0f) * PAL_SPEED(PER_SEC(1));
            scratch[0] = FastCos(angle) * speed;
            scratch[1] = FastSin(angle) * speed;
            scratch[2] = 0.0f;
            scratch[2] = math_random_float_range(5.0f, 8.0f) * PAL_SPEED(PER_SEC(1));
            qcopy(debris_vars, scratch);
        } else qcopy(debris_vars, velocity);
        if (FastVecLength(spin) == 0.0f) {
            vec_random_direction(scratch, PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(360))));
            qcopy((debris_vars + 0x10), scratch);
        } else qcopy((debris_vars + 0x10), spin);
        if (FastVecLength(scale) == 0.0f && ((float *)scale)[3] == 0.0f) {
            float scale_factor;
            qcopy(scratch, debris->pclass->bsphere);
            scale_factor = debris->scale * 0.0009765625f;
            FastVecScale(scratch, scratch, scale_factor);
            scratch[3] = scratch[3] * scale_factor;
            qcopy((debris_vars + 0x20), scratch);
        } else qcopy((debris_vars + 0x20), scale);
        refresh_moby_spatial_bounds(debris);
    }
    return debris;
}
