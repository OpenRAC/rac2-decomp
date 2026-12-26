#include "common.h"
#include "pvars/debris_piece2.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

/* Spawns a piece of flying debris from a parent moby with random speed, spin and lifetime. */
unsigned char *debris_spawn(Moby *parent, int kind, void *position, void *rotation, int lifetime, int flags, void *velocity, void *spin, void *scale, float gravity, float width)
{
    float scratch[4];
    Moby *debris = CreateMoby(kind);
    DebrisPiece2Vars *debris_vars;
    float angle, speed, unit;
    if (debris) {
        float ratio = parent->scale / parent->pclass->scale;
        debris->scale = debris->pclass->scale * ratio;
        debris->in_view = 1;
        debris->flags |= MOBY_OWN_MATRIX;
        debris_vars = debris->pvars;
        *(unsigned long long *)&debris->light = *(unsigned long long *)&parent->light;
        debris->state = 1;
        qcopy(debris->position, position);
        euler_rotation_basis(debris->rot_rows, rotation);
        debris->update_dist = 255;
        debris->draw_dist = 128;
        debris->collision = 0;
        if (lifetime == 0) debris_vars->timer = FloatToInt(math_random_float_range(60.0f, 120.0f));
        else debris_vars->timer = lifetime;
        debris_vars->flags = flags;
        debris_vars->bounces = 0;
        if (debris_vars->gravity == 0.0f) debris_vars->gravity = math_random_float_range(10.0f, 15.0f) * 0.00027777778f;
        else debris_vars->gravity = gravity;
        if (width != 0.0f) {
            *(float *)((char *)debris_vars + 0x3c) = width;
            debris_vars->flags |= 4;
        }
        if (FastVecLength(velocity) == 0.0f) {
            angle = math_random_angle();
            unit = 0.016666668f;
            speed = math_random_float_range(2.0f, 4.0f) * unit;
            scratch[0] = FastCos(angle) * speed;
            scratch[1] = FastSin(angle) * speed;
            scratch[2] = 0.0f;
            scratch[2] = math_random_float_range(5.0f, 8.0f) * unit;
            qcopy(debris_vars, scratch);
        } else qcopy(debris_vars, velocity);
        if (FastVecLength(spin) == 0.0f) {
            vec_random_direction(scratch, 0.052359886f, 0.10471977f);
            qcopy((debris_vars->angles), scratch);
        } else qcopy((debris_vars->angles), spin);
        if (FastVecLength(scale) == 0.0f && ((float *)scale)[3] == 0.0f) {
            float scale_factor;
            qcopy(scratch, (debris->pclass->bsphere));
            scale_factor = debris->scale * 0.0009765625f;
            FastVecScale(scratch, scratch, scale_factor);
            scratch[3] = scratch[3] * scale_factor;
            qcopy((debris_vars->probe_offset), scratch);
        } else qcopy((debris_vars->probe_offset), scale);
        refresh_moby_spatial_bounds(debris);
    }
    return debris;
}
