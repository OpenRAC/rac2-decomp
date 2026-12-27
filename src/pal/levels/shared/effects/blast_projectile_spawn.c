#include "common.h"
#include "game/math.h"
#include "vector_math.h"
/* blast_projectile_spawn_pal, the PAL copy of blast_projectile_spawn: the same C with the two 15-frame
   effect durations become 12. */
#include "moby_classes.h"
#include "pvars/blast_projectile.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern u8 *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);
extern float g_blast_projectile_scale __attribute__((sda));
extern s32 g_blast_ground_effect_type_a __attribute__((sda));
extern s32 g_blast_ground_effect_type_b __attribute__((sda));
extern Vec4 g_zero_vector_l12 MACRO_ADDR;

/* The snivelak_spawn_spark_projectile spawner for the 0xEA5 object: places it at the position with the
   velocity, hands it to its owner, and starts two particle bursts on it. The burst table is a
   MACRO_ADDR object, so its lui/addiu pair is emitted again for each call. */
u8 *blast_projectile_spawn_pal(Moby *owner, VecQuad *velocity, VecQuad *position, float speed)
{
    Moby *obj;
    BlastProjectileVars *state;
    u8 *pos;
    float scale;
    obj = CreateMoby(MOBY_CLASS_BLAST_PROJECTILE);
    if (obj) {
        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = (s64)owner->light;
        pos = obj->position;
        qcopy(pos, position);
        state = obj->pvars;
        qcopy(state, velocity);
        state->speed = speed;
        state->size = 0.15f;
        state->owner = owner;
        obj->flags |= MOBY_SEE_THROUGH | MOBY_BLENDS_ADD;
        qcopy(obj->rot, owner->rot);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 128;
        obj->scale = g_blast_projectile_scale;
        obj->flags |= MOBY_OWN_MATRIX;
        state->frames = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(pos, 12, g_blast_ground_effect_type_a, 0, 10, &g_zero_vector_l12, scale * 0.3f, scale, 0.0f, 0);
        part_spawn_ground_effect(pos, 12, g_blast_ground_effect_type_b, 1, -10, &g_zero_vector_l12, scale * 0.04f, scale * 0.4f, 0.0f, 0);
    }
    return obj;
}
