#include "names.h"
/* func_PAL_L02_0032D5F8, the PAL copy of func_L02_0032B468: the same C, where expr 0.016666668f becomes 0.020000001f; wrap func_002A7878(60.0f, 120.0f) (({e}) * 5.0f + 2.0f) * 0.. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float math_random_angle(void);
extern float FastCos(float);
extern float FastSin(float);
extern void euler_rotation_basis(void *, void *);
extern float math_random_float_range(float, float);
extern int FloatToInt(float);
extern float FastVecLength(void *);
extern void vec_random_direction(void *, float, float);
extern void FastVecScale(void *, void *, float);
extern void func_002A0F48(void *);

/* Spawns one flying fragment copied from a source object. It sets size, lifetime, speed, spin and bounds, picking random values when the caller passes zeros (PAL: 50 Hz scaling). */
char *part_spawn_flying_fragment_pal(char *source, int kind, VecQuad *position, void *rotation,
                      int lifetime, int flags, VecQuad *velocity, VecQuad *spin,
                      VecQuad *bounds, float speed) {
    Vec4 temporary;
    Moby *object = (unsigned char *)CreateMoby(kind);
    char *state;
    float scale, angle, radial;
    if (object) {
    scale = *(float *)(source + 0x2C) / *(float *)(*(char **)(source + 0x24) + 0x24);
    object->scale = *(float *)((char *)object->pclass + 0x24) * scale;
    object->in_view = 1;
    object->flags |= 0x100;
    state = object->pvars;
    object->light = *(long long *)(source + 0x38);
    object->state = 1;
    qcopy(object->position, position);
    euler_rotation_basis(object->rot_rows, rotation);
    object->update_dist = 0xFF;
    object->draw_dist = 0x80;
    object->collision = 0;
    if (!lifetime) *(int *)(state + 0x30) = FloatToInt(((math_random_float_range(60.0f, 120.0f)) * 5.0f + 2.0f) * 0.16666667f);
    else *(int *)(state + 0x30) = lifetime;
    *(int *)(state + 0x34) = flags;
    if (*(float *)(state + 0x38) == 0.0f)
        *(float *)(state + 0x38) = math_random_float_range(10.0f, 15.0f) * 0.00040000002f;
    else *(float *)(state + 0x38) = speed;
    if (FastVecLength(velocity) == 0.0f) {
        angle = math_random_angle();
        radial = math_random_float_range(2.0f, 4.0f) * (0.020000001f);
        temporary.f[0] = FastCos(angle) * radial;
        temporary.f[1] = FastSin(angle) * radial;
        temporary.f[2] = 0.0f;
        temporary.f[2] = math_random_float_range(5.0f, 8.0f) * (0.020000001f);
        qcopy(state, &temporary);
    } else qcopy(state, velocity);
    if (FastVecLength(spin) == 0.0f) {
        vec_random_direction(&temporary, 0.062831864f, 0.12566373f);
        qcopy(state + 0x10, &temporary);
    } else qcopy(state + 0x10, spin);
    if (FastVecLength(bounds) == 0.0f && ((float *)bounds)[3] == 0.0f) {
        qcopy(&temporary, (char *)object->pclass + 0x30);
        {
            float boundsScale = object->scale * 0.0009765625f;
            FastVecScale(&temporary, &temporary, boundsScale);
            temporary.f[3] *= boundsScale;
        }
        qcopy(state + 0x20, &temporary);
    } else qcopy(state + 0x20, bounds);
    func_002A0F48(object);
    }
    return object;
}
