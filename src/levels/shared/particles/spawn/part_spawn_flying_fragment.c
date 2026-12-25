/* KEPT: built with -g (config/cflags.txt), for the nop that its line label puts before the divide. */
#include "structs/moby.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Vec4;

/* The start of the class data that Moby.pclass points to. */
typedef struct {
    u8 unk_00[0x24];
    /* 0x24 */ f32 scale;
    u8 unk_28[8];
    /* 0x30 */ f32 bsphere[4]; /* in 1/1024 units (assumed) */
} MobyClass;

/* Moby.pvars of a fragment. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 spin[4];
    /* 0x20 */ f32 bsphere[4];
    /* 0x30 */ s32 life;
    /* 0x34 */ s32 flags;
    /* 0x38 */ f32 gravity;
} FragmentVars;

extern void euler_rotation_basis(void *out, void *rotation);
extern void func_002A0F48(Moby *moby);

/* Spawns a fragment of a class that flies off, with the size and light of the moby it comes from. A life, velocity,
   spin or bounding sphere of 0 gets a value by itself. */
Moby *part_spawn_flying_fragment(Moby *source, int oclass, TI128 *position, void *rotation, int life, int flags,
                                 TI128 *velocity, TI128 *spin, TI128 *bsphere, float gravity)
{
    Vec4 value;
    Moby *moby = CreateMoby(oclass);
    FragmentVars *vars;
    float scale, angle, speed;

    if (moby) {
        scale = source->scale / ((MobyClass *)source->pclass)->scale;
        moby->scale = ((MobyClass *)moby->pclass)->scale * scale;
        moby->in_view = 1;
        moby->flags |= 0x100;
        vars = moby->pvars;
        moby->light = source->light;
        moby->state = 1;
        qcopy(moby->position, position);
        euler_rotation_basis(moby->rot_rows, rotation);
        moby->update_dist = 255;
        moby->draw_dist = 128;
        moby->collision = 0;
        if (!life) {
            vars->life = FloatToInt(math_random_float_range(60.0f, 120.0f));
        } else {
            vars->life = life;
        }
        vars->flags = flags;
        /* BUG: this looks at the old value in the pvars, not at the parameter, so a new moby whose pvars are 0 never
           gets the gravity that was asked for (assumed). */
        if (vars->gravity == 0.0f) {
            vars->gravity = math_random_float_range(10.0f, 15.0f) * 0.00027777778f /* 1 / (60 * 60) */;
        } else {
            vars->gravity = gravity;
        }
        if (FastVecLength(velocity) == 0.0f) {
            angle = math_random_angle();
            speed = math_random_float_range(2.0f, 4.0f) * (1.0f / 60.0f);
            value.f[0] = math_fast_sin_or_cos_a(angle) * speed;
            value.f[1] = math_fast_sin_or_cos_b(angle) * speed;
            value.f[2] = 0.0f;
            value.f[2] = math_random_float_range(5.0f, 8.0f) * (1.0f / 60.0f);
            qcopy(vars->velocity, &value);
        } else {
            qcopy(vars->velocity, velocity);
        }
        if (FastVecLength(spin) == 0.0f) {
            vec_random_direction(&value, 0.052359887f /* 3 degrees */, 0.10471977f /* 6 degrees */);
            qcopy(vars->spin, &value);
        } else {
            qcopy(vars->spin, spin);
        }
        if ((FastVecLength(bsphere) == 0.0f) && (((float *)bsphere)[3] == 0.0f)) {
            qcopy(&value, ((MobyClass *)moby->pclass)->bsphere);
            {
                float bsphere_scale = moby->scale * (1.0f / 1024.0f);

                FastVecScale(&value, &value, bsphere_scale);
                value.f[3] *= bsphere_scale;
            }
            qcopy(vars->bsphere, &value);
        } else {
            qcopy(vars->bsphere, bsphere);
        }
        func_002A0F48(moby);
    }
    return moby;
}
