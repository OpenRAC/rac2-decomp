#include "include_asm.h"

#include "common.h"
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
extern Moby *CreateMoby(int);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);

/* Spawn class 0xB7F at a position, owned by a parent, with a random spin. */
Moby *part_spawn_spinning_effect_moby_pal(Moby *parent, f32 *rot, f32 *pos, s32 unused, s32 arg, f32 scale)
{
    Moby *m = CreateMoby(0xB7F);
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
        pv->f1C = math_random_float_range(0.25132746f, 0.75398237f);
        pv->f20 = 1.0f;
        pv->f24 = arg;
        m->alpha = 0x5D;
        m->flags |= 0x100;
        m->scale = math_random_float_range(0.01f, 0.0125f) * pv->f20;
    }
    return m;
}



