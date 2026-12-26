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
    float vec[4];
    Moby *moby = CreateMoby(kind);
    unsigned char *vars;
    float angle, speed;
    if (moby) {
        float ratio = parent->scale / parent->pclass->scale;
        moby->scale = moby->pclass->scale * ratio;
        moby->in_view = 1;
        moby->flags |= MOBY_OWN_MATRIX;
        vars = moby->pvars;
        moby->light = parent->light;
        moby->state = 1;
        qcopy(moby->position, position);
        euler_rotation_basis(moby->rot_rows, rotation);
        moby->update_dist = 255;
        moby->draw_dist = 128;
        moby->collision = 0;
        if (lifetime == 0) *(short *)(vars + 0x30) = FloatToInt(((math_random_float_range(60.0f, 120.0f)) * 5.0f + 2.0f) * 0.16666667f);
        else *(short *)(vars + 0x30) = lifetime;
        *(int *)(vars + 0x34) = flags;
        *(short *)(vars + 0x32) = 0;
        if (*(float *)(vars + 0x38) == 0.0f) *(float *)(vars + 0x38) = math_random_float_range(10.0f, 15.0f) * PAL_ACCEL(PER_SEC_SQ(1));
        else *(float *)(vars + 0x38) = gravity;
        if (width != 0.0f) {
            *(float *)(vars + 0x3c) = width;
            *(int *)(vars + 0x34) |= 4;
        }
        if (FastVecLength(velocity) == 0.0f) {
            angle = math_random_angle();
            speed = math_random_float_range(2.0f, 4.0f) * PAL_SPEED(PER_SEC(1));
            vec[0] = FastCos(angle) * speed;
            vec[1] = FastSin(angle) * speed;
            vec[2] = 0.0f;
            vec[2] = math_random_float_range(5.0f, 8.0f) * PAL_SPEED(PER_SEC(1));
            qcopy(vars, vec);
        } else qcopy(vars, velocity);
        if (FastVecLength(spin) == 0.0f) {
            vec_random_direction(vec, PAL_SPEED(PER_SEC(DEG(180))), PAL_SPEED(PER_SEC(DEG(360))));
            qcopy((vars + 0x10), vec);
        } else qcopy((vars + 0x10), spin);
        if (FastVecLength(scale) == 0.0f && ((float *)scale)[3] == 0.0f) {
            float size_factor;
            qcopy(vec, moby->pclass->bsphere);
            size_factor = moby->scale * 0.0009765625f;
            FastVecScale(vec, vec, size_factor);
            vec[3] = vec[3] * size_factor;
            qcopy((vars + 0x20), vec);
        } else qcopy((vars + 0x20), scale);
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
