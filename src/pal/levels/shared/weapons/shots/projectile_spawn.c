/* projectile_l09_spawn_pal, the PAL copy of projectile_l09_spawn: the same C, where scale FloatToInt(ticks). */
#include "common.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"

/* projectile_l09_spawn_pal needs -g (its divisions keep their two-nop hazard pairs). */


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
extern void projectile_init_direction(char *);

/* Integer arguments stay pos, owner, dir, a, b ($a0-$t0) and float arguments f, range, c, d
   ($f12-$f15); only the interleaving of the two banks is chosen. */
/* Spawns a projectile at a position flying along a direction, works out how many frames it lives (PAL: 50 Hz ticks) and returns it. */
char *projectile_l09_spawn_pal(void *pos, char *owner, float f, float range, float c, void *dir, int a,
                        int b, float d)
{
    Moby *obj = CreateMoby(MOBY_CLASS_SHOT);

    if (obj) {
        float length, ticks, factor;
        ProjectileState *st = obj->pvars;

        obj->update_dist = 255;
        obj->flags = MOBY_OWN_MATRIX;
        obj->state = 0;
        qcopy(&st->direction, dir);
        qcopy(obj->position, pos);
        st->range = range;
        qcopy(obj->rot_rows, &st->direction);
        FastVecCross(obj->rot_rows[1], obj->rot_rows, g_hero.gravity_dir);
        vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], -1.0f);
        FastVecCross(obj->rot_rows[2], obj->rot_rows[1], obj->rot_rows);
        length = FastVecLength(dir);
        ticks = st->range / length;
        st->ticks = PAL_FRAMES(FloatToInt(ticks));
        length = IntToFloat(st->ticks);
        factor = g_projectile_spawn_factor;
        st->owner = owner;
        st->f = f;
        st->a = a;
        st->b = b;
        st->inverse_ticks = 1.0f / length;
        st->c = c;
        obj->scale = obj->pclass->scale * factor;
        obj->state = 0;
        st->d = d;
        projectile_init_direction(obj);
        PlayMobySound(0, 0, obj);
        refresh_moby_spatial_bounds(obj);
    }
    return obj;
}
