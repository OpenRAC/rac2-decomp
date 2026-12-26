#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"


/* Creates a Mini Nuke projectile at the given place and speed, with a random spin. */
char *mini_nuke_projectile_spawn(int shooter, VecQuad *position, VecQuad *velocity)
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
        *(VecQuad *)moby->position = *position;
        *(VecQuad *)vars = *velocity;
        moby->scale = 0.01f;
        lo = PER_SEC(DEG(180));
        hi = PER_SEC(DEG(360));
        spinSpeed = math_random_float_range(lo, hi);
        *(float *)(vars + 0x10) = spinSpeed;
        spinSpeed = math_random_float_range(lo, hi);
        *(float *)(vars + 0x14) = spinSpeed;
        *(int *)(vars + 0x30) = shooter;
        *(int *)(vars + 0x18) = 0;
        *(int *)(vars + 0x34) = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
