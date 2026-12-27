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
Moby *part_spawn_spinning_effect_moby_pal(Moby *parent, f32 *rot, f32 *pos, s32 unused, s32 unk_value, f32 scale)
{
    Moby *moby = CreateMoby(MOBY_CLASS_SMALL_PROJECTILE);
    if (moby != 0) {
        Pvar *effect;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        moby->light = (s64)parent->light;
        qcopy(moby->position, pos);
        effect = moby->pvars;
        qcopy(effect->rot, rot);
        effect->parent = parent;
        effect->scale = scale;
        effect->f18 = math_random_angle();
        effect->f1C = math_random_float_range(PAL_SPEED(PER_SEC(DEG(720))), PAL_SPEED(DEG(36)));
        effect->f20 = 1.0f;
        effect->f24 = unk_value;
        moby->alpha = 0x5D;
        moby->flags |= MOBY_OWN_MATRIX;
        moby->scale = math_random_float_range(0.01f, 0.0125f) * effect->f20;
    }
    return moby;
}
