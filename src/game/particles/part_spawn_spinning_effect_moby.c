#include "structs/moby.h"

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

extern float math_random_angle(void);
extern float math_random_float_range(float low, float high);

/* Makes a small effect that spins, at a place, with the light of its parent. Returns the moby, or 0. */
Moby *part_spawn_spinning_effect_moby(Moby *parent, f32 *rot, f32 *position, s32 unused, s32 unk_value, f32 scale)
{
    Moby *moby = CreateMoby(0xB7F /* moby class 2943 */);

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
        effect->turn = math_random_float_range(0.20943955f, 0.6283186f);
        effect->size_factor = 1.0f;
        effect->unk_24 = unk_value;
        moby->alpha = 0x5D;
        moby->flags |= MOBY_OWN_MATRIX;
        moby->scale = math_random_float_range(0.01f, 0.0125f) * effect->size_factor;
    }
    return moby;
}
