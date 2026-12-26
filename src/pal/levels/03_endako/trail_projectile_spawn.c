#include "include_asm.h"

#include "common.h"
#include "pvars/endako_trail_projectile.h"
#include "structs/moby.h"
extern void moby_init_child_from_parent(char *, char *);
extern f32 fast_arc_tan(f32, f32);
extern f32 vec_length_xy(f32 *);
extern f32 g_trail_projectile_scale __attribute__((sda));

/* Spawns a trail projectile from a parent object at the given position, with the given velocity
   and damage, aimed along its velocity. Returns the new moby or 0. */
char *trail_projectile_spawn_pal(char *parent, char *position, f32 *velocity, s32 damage)
{
    Moby *moby = CreateMoby(0xA02);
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
            moby->scale = *(f32 *)((u32)((u8 *)moby->pclass) + 0x24)
                * scale;
        }
    }
    return moby;
}
