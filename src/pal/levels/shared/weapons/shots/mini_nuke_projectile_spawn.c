#include "common.h"
#include "pvars/mini_nuke_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float math_random_float_range(float lo, float hi);
extern int part_alloc_effect_slot(char *object, int a, float b, float c, float d);
extern void func_002A0F48(char *object);

/* Creates a Mini Nuke projectile at the given place and speed, with a random spin. */
char *mini_nuke_projectile_spawn_pal(int shooter, VecQuad *position, VecQuad *velocity)
{
    Moby *projectile;
    MiniNukeProjectileVars *vars;
    float spin;
    float lo;
    float hi;

    projectile = CreateMoby(0xC07);
    if (projectile != 0) {
        short v = 0xFF;

        vars = projectile->pvars;
        projectile->draw_dist = v;
        projectile->update_dist = v;
        projectile->state = 0;
        *(VecQuad *)projectile->position = *position;
        *(VecQuad *)vars->unk_00 = *velocity;
        projectile->scale = 0.01f;
        lo = 0.062831864f;
        hi = 0.12566373f;
        spin = math_random_float_range(lo, hi);
        vars->spin_10 = spin;
        spin = math_random_float_range(lo, hi);
        vars->spin_14 = spin;
        vars->shooter = shooter;
        vars->unk_18 = 0;
        vars->effect_slot = part_alloc_effect_slot(projectile, 0, 1.0f, 1.0f, 1.0f);
        func_002A0F48(projectile);
    }
    return projectile;
}
