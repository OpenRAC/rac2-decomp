#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/endako_trail_projectile.h"
#include "structs/moby.h"
extern f32 g_trail_projectile_scale __attribute__((sda));

/* Spawns a trail projectile from a parent object at the given position, with the given velocity
   and damage, aimed along its velocity. Returns the new moby or 0. */
char *trail_projectile_spawn_pal(char *parent, char *position, f32 *velocity, s32 damage)
{
    Moby *moby = CreateMoby(MOBY_CLASS_TRAIL_PROJECTILE);
    EndakoTrailProjectileVars *vars;

    if (moby != 0) {
        vars = moby->pvars;
        moby_init_child_from_parent(moby, parent);
        qcopy(moby->position, position);
        qcopy(vars, velocity);
        moby->rot[2] = fast_arc_tan(velocity[0], velocity[1]);
        {
            f32 xy_length = vec_length_xy(velocity);
            f32 angle = -fast_arc_tan(xy_length, velocity[2]);
            f32 scale = g_trail_projectile_scale;

            moby->rot[1] = angle;
            vars->timer = 0x64;
            vars->damage = damage;
            moby->scale = moby->pclass->scale
                * scale;
        }
    }
    return moby;
}
