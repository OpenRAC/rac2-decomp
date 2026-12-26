#include "common.h"
#include "structs/moby.h"
extern void euler_rotation_basis(void *, void *);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern float FastVecLength(void *);
extern void FastVecScale(void *, void *, float);
extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern void vec_random_direction(void *, float, float);
extern void func_002A0F48(void *);

/* Spawns a piece of flying debris from a parent moby with random speed, spin and lifetime. */
unsigned char *debris_spawn(Moby *parent, int kind, void *position, void *rotation, int lifetime, int flags, void *velocity, void *spin, void *scale, float gravity, float width)
{
    float scratch[4];
    Moby *debris = CreateMoby(kind);
    unsigned char *debris_vars;
    float angle, speed, unit;
    if (debris) {
        float ratio = parent->scale / *(float *)(parent->pclass + 0x24);
        debris->scale = *(float *)(debris->pclass + 0x24) * ratio;
        debris->in_view = 1;
        debris->flags |= 0x100;
        debris_vars = debris->pvars;
        *(unsigned long long *)&debris->light = *(unsigned long long *)&parent->light;
        debris->state = 1;
        qcopy(debris->position, position);
        euler_rotation_basis(debris->rot_rows, rotation);
        debris->update_dist = 255;
        debris->draw_dist = 128;
        debris->collision = 0;
        if (lifetime == 0) *(short *)(debris_vars + 0x30) = FloatToInt(math_random_float_range(60.0f, 120.0f));
        else *(short *)(debris_vars + 0x30) = lifetime;
        *(int *)(debris_vars + 0x34) = flags;
        *(short *)(debris_vars + 0x32) = 0;
        if (*(float *)(debris_vars + 0x38) == 0.0f) *(float *)(debris_vars + 0x38) = math_random_float_range(10.0f, 15.0f) * 0.00027777778f;
        else *(float *)(debris_vars + 0x38) = gravity;
        if (width != 0.0f) {
            *(float *)(debris_vars + 0x3c) = width;
            *(int *)(debris_vars + 0x34) |= 4;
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
            qcopy((debris_vars + 0x10), scratch);
        } else qcopy((debris_vars + 0x10), spin);
        if (FastVecLength(scale) == 0.0f && ((float *)scale)[3] == 0.0f) {
            float scale_factor;
            qcopy(scratch, (debris->pclass + 0x30));
            scale_factor = debris->scale * 0.0009765625f;
            FastVecScale(scratch, scratch, scale_factor);
            scratch[3] = scratch[3] * scale_factor;
            qcopy((debris_vars + 0x20), scratch);
        } else qcopy((debris_vars + 0x20), scale);
        func_002A0F48(debris);
    }
    return debris;
}
