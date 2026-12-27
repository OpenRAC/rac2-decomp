#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

/* projectile_l09_spawn needs -g (its divisions keep their two-nop hazard pairs). */


/* The spawned projectile's state block (object + 0x68). */
typedef struct {
    char pad00[0x30];
    VecQuad direction;
    char *owner;
    int pad44;
    int ticks;
    float inverseTicks, explosion_scale, damage, range;
    int pad5c;
    float hit_force;
    int a, b;
} ProjectileState;

extern float g_projectile_spawn_factor __attribute__((sda));
extern void projectile_init_direction(char *);

/* Integer arguments stay pos, owner, dir, a, b ($a0-$t0) and float arguments f, range, c, d
   ($f12-$f15); only the interleaving of the two banks is chosen. */
/* Spawns a projectile at a position flying along a direction, works out how many frames it lives and returns it. */
char *projectile_l09_spawn(void *pos, char *owner, float damage, float range, float hit_force, void *dir, int a,
                        int b, float explosion_scale)
{
    Moby *moby = CreateMoby(MOBY_CLASS_SHOT);

    if (moby) {
        float length, flight_ticks, scale_factor;
        ProjectileState *vars = moby->pvars;

        moby->update_dist = 255;
        moby->flags = MOBY_OWN_MATRIX;
        moby->state = 0;
        qcopy(&vars->direction, dir);
        qcopy(moby->position, pos);
        vars->range = range;
        qcopy(moby->rot_rows, &vars->direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], -1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        length = FastVecLength(dir);
        flight_ticks = vars->range / length;
        vars->ticks = FloatToInt(flight_ticks);
        length = IntToFloat(vars->ticks);
        scale_factor = g_projectile_spawn_factor;
        vars->owner = owner;
        vars->damage = damage;
        vars->a = a;
        vars->b = b;
        vars->inverseTicks = 1.0f / length;
        vars->hit_force = hit_force;
        moby->scale = moby->pclass->scale * scale_factor;
        moby->state = 0;
        vars->explosion_scale = explosion_scale;
        projectile_init_direction(moby);
        PlayMobySound(0, 0, moby);
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
