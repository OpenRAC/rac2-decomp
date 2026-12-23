#include "include_asm.h"
#include "common.h"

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

extern char *CreateMoby(int);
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
    char *moby = CreateMoby(0x5DE /* moby class 1502 */);

    if (moby) {
        float length, flight_ticks, scale_factor;
        ProjectileState *vars = *(ProjectileState **)(moby + 0x68);

        *(unsigned char *)(moby + 0x30) = 255;
        *(short *)(moby + 0x34) = 256;
        *(unsigned char *)(moby + 0x20) = 0;
        qcopy(&vars->direction, dir);
        qcopy(moby + 0x10, pos);
        vars->range = range;
        qcopy(moby + 0xC0, &vars->direction);
        FastVecCross(moby + 0xD0, moby + 0xC0, g_hero_state_block);
        vec_scale_to_length(moby + 0xD0, moby + 0xD0, -1.0f);
        FastVecCross(moby + 0xE0, moby + 0xD0, moby + 0xC0);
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
        *(float *)(moby + 0x2C) = *(float *)(*(char **)(moby + 0x24) + 0x24) * scale_factor;
        *(unsigned char *)(moby + 0x20) = 0;
        vars->explosion_scale = explosion_scale;
        projectile_init_direction(moby);
        PlayMobySound(0, 0, moby);
        func_002A0F48(moby);
    }
    return moby;
}
