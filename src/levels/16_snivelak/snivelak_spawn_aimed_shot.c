#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/projectile5.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
extern u8 *part_spawn_ground_effect(void *, s32, float, float, s32, s32, s32, void *, float, s32);
extern float g_snivelak_shot_scale __attribute__((sda));
extern s32 g_snivelak_glow_texture_a __attribute__((sda));
extern s32 g_snivelak_glow_texture_b __attribute__((sda));
extern Vec4 g_zero_vector_l16 __attribute__((sda));

/* Spawns the 0xEBD object at the position with the velocity, aims it along the velocity,
   hands it to its owner and starts two particle bursts on it. */
/* Spawns a flying shot at the position, aims it along its velocity and starts two particle bursts. */
u8 *snivelak_spawn_aimed_shot(float speed, Moby *owner, float *velocity, VecQuad *position)
{
    Moby *obj;
    Projectile5Vars *state;
    u8 *pos;
    u8 *rotation;
    u8 *axis;
    float scale;
    float angle;
    obj = CreateMoby(MOBY_CLASS_PROJECTILE_3);
    if (obj) {
        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = owner->light;
        pos = obj->position;
        qcopy(pos, position);
        state = obj->pvars;
        qcopy(state, velocity);
        state->owner = owner;
        state->speed = speed;
        state->unk_20 = 0.15f;
        obj->flags |= MOBY_SEE_THROUGH | MOBY_BLENDS_ADD;
        rotation = obj->rot_rows;
        axis = obj->rot_rows[1];
        obj->rot[2] = FastAddRotations(fast_arc_tan(velocity[0], velocity[1]), DEG(90));
        obj->rot[0] = -fast_arc_tan(vec_length_xy(velocity), velocity[2]);
        angle = math_random_angle();
        math_apply_axis_rotation_to_quat(obj->rot_rows[2], obj->rot_rows[2], axis, angle);
        math_apply_axis_rotation_to_quat(rotation, rotation, axis, angle);
        euler_rotation_basis(rotation, obj->rot);
        obj->alpha = 128;
        obj->scale = g_snivelak_shot_scale;
        obj->flags |= MOBY_OWN_MATRIX;
        state->frames = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(pos, 15, scale * 0.3f, scale, g_snivelak_glow_texture_a, 0, 10, &g_zero_vector_l16, 0.0f, 0);
        part_spawn_ground_effect(pos, 15, scale * 0.04f, scale * 0.4f, g_snivelak_glow_texture_b, 1, -10, &g_zero_vector_l16, 0.0f, 0);
    }
    return obj;
}
