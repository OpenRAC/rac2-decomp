#include "common.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/homing_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern u8 *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);
extern float g_snivelak_spark_value __attribute__((sda));
extern s32 g_dust_puff_effect_main_l16 __attribute__((sda));
extern s32 g_dust_puff_effect_side_l16 __attribute__((sda));
extern Vec4 g_zero_vector_l16 __attribute__((sda));

/* Spawns the 0xF7A object at the position with the velocity, hands it to its owner, and
   starts two particle bursts on it. */
u8 *snivelak_spawn_spark_projectile_pal(Moby *owner, VecQuad *velocity, VecQuad *position, float speed)
{
    Moby *obj;
    HomingProjectileVars *state;
    u8 *pos;
    float scale;
    obj = CreateMoby(MOBY_CLASS_HOMING_PROJECTILE_2);
    if (obj) {
        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = (s64)owner->light;
        pos = obj->position;
        qcopy(pos, position);
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        state = obj->pvars;
        qcopy(state, velocity);
        state->speed = speed;
        state->size = 0.15f;
        state->owner = owner;
        obj->flags |= MOBY_SEE_THROUGH | MOBY_BLENDS_ADD;
        qcopy(obj->rot, owner->rot);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 128;
        obj->scale = g_snivelak_spark_value;
        obj->flags |= MOBY_OWN_MATRIX;
        state->frames = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(pos, 12, g_dust_puff_effect_main_l16, 0, 10, &g_zero_vector_l16, scale * 0.3f, scale, 0.0f, 0);
        part_spawn_ground_effect(pos, 12, g_dust_puff_effect_side_l16, 1, -10, &g_zero_vector_l16, scale * 0.04f, scale * 0.4f, 0.0f, 0);
    }
    return obj;
}
