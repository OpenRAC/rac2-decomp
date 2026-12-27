/* projectile_spawn_l09_pal, the PAL copy of projectile_spawn_l09: the same C, where scale FloatToInt(ticks). */
#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

/* projectile_spawn_l09_pal needs -g (its divisions keep their two-nop hazard pairs). */


/* The spawned projectile's state block (object + 0x68). */
typedef struct {
    char pad00[0x30];
    VecQuad direction;
    char *owner;
    int pad44;
    int ticks;
    float inverse_ticks, d, f, range;
    int pad5c;
    float c;
    int a, b;
} ProjectileState;

extern float g_projectile_spawn_factor __attribute__((sda));

/* Integer arguments stay pos, owner, dir, a, b ($a0-$t0) and float arguments f, range, c, d
   ($f12-$f15); only the interleaving of the two banks is chosen. */
/* Spawns a projectile at a position flying along a direction, works out how many frames it lives (PAL: 50 Hz ticks) and returns it. */
char *projectile_spawn_l09_pal(void *pos, char *owner, float damage, float range, float hit_force, void *dir, int a,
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
        vars->ticks = PAL_FRAMES(FloatToInt(flight_ticks));
        length = IntToFloat(vars->ticks);
        scale_factor = g_projectile_spawn_factor;
        vars->owner = owner;
        vars->f = damage;
        vars->a = a;
        vars->b = b;
        vars->inverse_ticks = 1.0f / length;
        vars->c = hit_force;
        moby->scale = moby->pclass->scale * scale_factor;
        moby->state = 0;
        vars->d = explosion_scale;
        projectile_init_direction(moby);
        PlayMobySound(0, 0, moby);
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
