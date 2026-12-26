#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* func_L09_003AE8C8 needs -g (its divisions keep their two-nop hazard pairs). */

typedef int TI128 __attribute__((mode(TI)));

/* The spawned projectile's state block (object + 0x68). */
typedef struct {
    char pad00[0x30];
    TI128 direction;
    char *owner;
    int pad44;
    int ticks;
    float inverseTicks, explosion_scale, damage, range;
    int pad5c;
    float hit_force;
    int a, b;
} ProjectileState;

extern char g_hero_state_block[];
extern float g_projectile_spawn_factor __attribute__((sda));
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float FastVecLength(void *);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void projectile_init_direction(char *);
extern int PlayMobySound(int, int, char *);
extern void func_002A0F48(char *);

/* Integer arguments stay pos, owner, dir, a, b ($a0-$t0) and float arguments f, range, c, d
   ($f12-$f15); only the interleaving of the two banks is chosen. */
/* Spawns a projectile at a position flying along a direction, works out how many frames it lives and returns it. */
char *projectile_l09_spawn(void *pos, char *owner, float damage, float range, float hit_force, void *dir, int a,
                        int b, float explosion_scale)
{
    Moby *moby = CreateMoby(0x5DE /* moby class 1502 */);

    if (moby) {
        float length, flight_ticks, scale_factor;
        ProjectileState *vars = moby->pvars;

        moby->update_dist = 255;
        moby->flags = 256;
        moby->state = 0;
        qcopy(&vars->direction, dir);
        qcopy(moby->position, pos);
        vars->range = range;
        qcopy(moby->rot_rows, &vars->direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, g_hero_state_block);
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
        moby->scale = *(float *)(moby->pclass + 0x24) * scale_factor;
        moby->state = 0;
        vars->explosion_scale = explosion_scale;
        projectile_init_direction(moby);
        PlayMobySound(0, 0, moby);
        func_002A0F48(moby);
    }
    return moby;
}
