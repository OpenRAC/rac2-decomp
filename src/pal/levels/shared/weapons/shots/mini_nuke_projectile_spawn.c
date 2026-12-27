#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "pvars/mini_nuke_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"

/* Creates a Mini Nuke projectile at the given place and speed, with a random spin. */
char *mini_nuke_projectile_spawn_pal(int shooter, VecQuad *position, VecQuad *velocity)
{
    Moby *moby;
    MiniNukeProjectileVars *vars;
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
        lo = PAL_SPEED(PER_SEC(DEG(180)));
        hi = PAL_SPEED(PER_SEC(DEG(360)));
        spinSpeed = math_random_float_range(lo, hi);
        vars->spin_10 = spinSpeed;
        spinSpeed = math_random_float_range(lo, hi);
        vars->spin_14 = spinSpeed;
        vars->shooter = shooter;
        vars->unk_18 = 0;
        vars->effect_slot = part_alloc_effect_slot(moby, 0, 1.0f, 1.0f, 1.0f);
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
