#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));


extern float math_random_float_range(float lo, float hi);

extern int part_alloc_effect_slot(char *object, int a, float b, float c, float d);

extern void func_002A0F48(char *object);

/* Creates a Mini Nuke projectile at the given place and speed, with a random spin. */
char *mini_nuke_projectile_spawn(int shooter, TI128 *position, TI128 *velocity)
{
    Moby *moby;
    char *vars;
    float spinSpeed;
    float lo;
    float hi;

    moby = CreateMoby(MOBY_CLASS_MINI_NUKE_PROJECTILE);
    if (moby != 0) {
        short alphaValue = 0xFF;

        vars = moby->pvars;
        moby->draw_dist = alphaValue;
        moby->update_dist = alphaValue;
        moby->state = 0;
        *(TI128 *)moby->position = *position;
        *(TI128 *)vars = *velocity;
        moby->scale = 0.01f;
        lo = 0.052359886f;
        hi = 0.10471977f;
        spinSpeed = math_random_float_range(lo, hi);
        *(float *)(vars + 0x10) = spinSpeed;
        spinSpeed = math_random_float_range(lo, hi);
        *(float *)(vars + 0x14) = spinSpeed;
        *(int *)(vars + 0x30) = shooter;
        *(int *)(vars + 0x18) = 0;
        *(int *)(vars + 0x34) = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
        func_002A0F48(moby);
    }
    return moby;
}
