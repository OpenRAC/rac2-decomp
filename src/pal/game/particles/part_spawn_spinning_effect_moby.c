#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "structs/moby.h"
typedef struct {
    f32 rot[4];
    void *parent;
    f32 scale;
    f32 f18;
    f32 f1C;
    f32 f20;
    s32 f24;
} Pvar;

/* Spawn class 0xB7F at a position, owned by a parent, with a random spin. */
Moby *part_spawn_spinning_effect_moby_pal(Moby *parent, f32 *rot, f32 *pos, s32 unused, s32 arg, f32 scale)
{
    Moby *m = CreateMoby(MOBY_CLASS_SMALL_PROJECTILE);
    if (m != 0) {
        Pvar *pv;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 1;
        m->state = 0;
        m->light = (s64)parent->light;
        qcopy(m->position, pos);
        pv = m->pvars;
        qcopy(pv->rot, rot);
        pv->parent = parent;
        pv->scale = scale;
        pv->f18 = math_random_angle();
        pv->f1C = math_random_float_range(PAL_SPEED(PER_SEC(DEG(720))), PAL_SPEED(DEG(36)));
        pv->f20 = 1.0f;
        pv->f24 = arg;
        m->alpha = 0x5D;
        m->flags |= 0x100;
        m->scale = math_random_float_range(0.01f, 0.0125f) * pv->f20;
    }
    return m;
}
