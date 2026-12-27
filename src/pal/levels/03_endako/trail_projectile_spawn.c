#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/endako_trail_projectile.h"
#include "structs/moby.h"
extern f32 g_trail_projectile_scale __attribute__((sda));

/* Spawns a trail projectile from a parent object at the given position, with the given velocity
   and damage, aimed along its velocity. Returns the new moby or 0. */
char *trail_projectile_spawn_pal(char *parent, char *position, f32 *direction, s32 damage)
{
    Moby *new_moby = CreateMoby(MOBY_CLASS_TRAIL_PROJECTILE);
    EndakoTrailProjectileVars *vars;

    if (new_moby != 0) {
        vars = new_moby->pvars;
        moby_init_child_from_parent(new_moby, parent);
        qcopy(new_moby->position, position);
        qcopy(vars, direction);
        new_moby->rot[2] = fast_arc_tan(direction[0], direction[1]);
        {
            f32 horizontal_length = vec_length_xy(direction);
            f32 angle = -fast_arc_tan(horizontal_length, direction[2]);
            f32 scale = g_trail_projectile_scale;

            new_moby->rot[1] = angle;
            vars->timer = 0x64;
            vars->damage = damage;
            new_moby->scale = new_moby->pclass->scale
                * scale;
        }
    }
    return new_moby;
}
