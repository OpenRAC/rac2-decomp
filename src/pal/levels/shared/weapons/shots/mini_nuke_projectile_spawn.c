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
    Moby *projectile;
    MiniNukeProjectileVars *vars;
    float spin;
    float lo;
    float hi;

    projectile = CreateMoby(MOBY_CLASS_MINI_NUKE_PROJECTILE);
    if (projectile != 0) {
        short v = 0xFF;

        vars = projectile->pvars;
        projectile->draw_dist = v;
        projectile->update_dist = v;
        projectile->state = 0;
        *(VecQuad *)projectile->position = *position;
        *(VecQuad *)vars->unk_00 = *velocity;
        projectile->scale = 0.01f;
        lo = PAL_SPEED(PER_SEC(DEG(180)));
        hi = PAL_SPEED(PER_SEC(DEG(360)));
        spin = math_random_float_range(lo, hi);
        vars->spin_10 = spin;
        spin = math_random_float_range(lo, hi);
        vars->spin_14 = spin;
        vars->shooter = shooter;
        vars->unk_18 = 0;
        vars->effect_slot = part_alloc_effect_slot(projectile, 0, 1.0f, 1.0f, 1.0f);
        refresh_moby_spatial_bounds(projectile);
    }
    return projectile;
}
