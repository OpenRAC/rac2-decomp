#include "moby_classes.h"
#include "structs/moby.h"
#include "units.h"
#include "vector_math.h"

/* The effect's own data. */
typedef struct {
    f32 rot[4];
    Moby *parent;
    f32 scale;
    f32 angle;
    f32 turn; /* added to the angle each frame: 12 to 36 degrees */
    f32 size_factor;
    s32 unk_24; /* the caller's value */
} SpinningEffect;


/* Makes a small effect that spins, at a place, with the light of its parent. Returns the moby, or 0. */
Moby *part_spawn_spinning_effect_moby(Moby *parent, f32 *rot, f32 *position, s32 unused, void *unk_value, f32 scale)
{
    Moby *moby = CreateMoby(MOBY_CLASS_SMALL_PROJECTILE);

    if (moby != 0) {
        SpinningEffect *effect;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->state = 0;
        moby->light = parent->light;
        qcopy(moby->position, position);
        effect = moby->pvars;
        qcopy(effect->rot, rot);
        effect->parent = parent;
        effect->scale = scale;
        effect->angle = math_random_angle();
        effect->turn = math_random_float_range(PER_SEC(DEG(720)), DEG(36));
        effect->size_factor = 1.0f;
        effect->unk_24 = unk_value;
        moby->alpha = 0x5D;
        moby->flags |= MOBY_OWN_MATRIX;
        moby->scale = math_random_float_range(0.01f, 0.0125f) * effect->size_factor;
    }
    return moby;
}
