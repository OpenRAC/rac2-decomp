/* func_PAL_L09_003B20E8, the PAL copy of func_L09_003AE8C8: the same C, where scale func_00283CF0(ticks). */
#include "common.h"
#include "structs/moby.h"

/* func_PAL_L09_003B20E8 needs -g (its divisions keep their two-nop hazard pairs). */

typedef int TI128 __attribute__((mode(TI)));

/* The spawned projectile's state block (object + 0x68). */
typedef struct {
    char pad00[0x30];
    TI128 direction;
    char *owner;
    int pad44;
    int ticks;
    float inverse_ticks, d, f, range;
    int pad5c;
    float c;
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
/* Spawns a projectile at a position flying along a direction, works out how many frames it lives (PAL: 50 Hz ticks) and returns it. */
char *projectile_l09_spawn_pal(void *pos, char *owner, float f, float range, float c, void *dir, int a,
                        int b, float d)
{
    Moby *obj = CreateMoby(0x5DE /* moby class 1502 */);

    if (obj) {
        float length, ticks, factor;
        ProjectileState *st = obj->pvars;

        obj->update_dist = 255;
        obj->flags = 256;
        obj->state = 0;
        qcopy(&st->direction, dir);
        qcopy(obj->position, pos);
        st->range = range;
        qcopy(obj->rot_rows, &st->direction);
        FastVecCross(obj->rot_rows[1], obj->rot_rows, g_hero_state_block);
        vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], -1.0f);
        FastVecCross(obj->rot_rows[2], obj->rot_rows[1], obj->rot_rows);
        length = FastVecLength(dir);
        ticks = st->range / length;
        st->ticks = (((int)(FloatToInt(ticks)) * 5 + 2) / 6);
        length = IntToFloat(st->ticks);
        factor = g_projectile_spawn_factor;
        st->owner = owner;
        st->f = f;
        st->a = a;
        st->b = b;
        st->inverse_ticks = 1.0f / length;
        st->c = c;
        obj->scale = *(float *)(obj->pclass + 0x24) * factor;
        obj->state = 0;
        st->d = d;
        projectile_init_direction(obj);
        PlayMobySound(0, 0, obj);
        func_002A0F48(obj);
    }
    return obj;
}
