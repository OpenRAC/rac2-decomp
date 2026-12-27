#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"
/* Spawns a projectile child: copies the launch direction and position, aims it, and
   queues its two particle trails (part_spawn_ground_effect). The table address is an .sdata macro
   word, rebuilt for each call. */

#include "moby_classes.h"
#include "pvars/flying_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_flying_shot_child_scale __attribute__((sda));
extern s32 g_flying_shot_spark_effect_a __attribute__((sda));
extern s32 g_flying_shot_spark_effect_b __attribute__((sda));
extern float g_flying_shot_vel_init_a __attribute__((sda));
extern float g_flying_shot_vel_init_b __attribute__((sda));
extern float g_flying_shot_vel_init_c __attribute__((sda));
extern float g_flying_shot_vel_init_d __attribute__((sda));
extern u8 g_zero_vec_l23[] MACRO_ADDR;

extern void *part_spawn_ground_effect(void *, s32, float, float, s32, s32, s32, void *, float, s32);

/* Creates a child shot with a particle trail, launched from a parent object in a given
   direction. */
u8 *flying_shot_create_child(Moby *parent, VecQuad *direction, VecQuad *position, s32 hit_state, float radius) {
    Moby *obj = CreateMoby(MOBY_CLASS_FLYING_SHOT_2);
    FlyingShotVars *payload;
    float rotationRandom;
    float particleRandom;
    float vel0, vel1, vel2, vel3;

    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->in_view = 1;
        obj->command = hit_state;
        obj->state = 0;
        obj->light = (s64)parent->light;
        qcopy(obj->position, position);
        payload = obj->pvars;
        qcopy(payload, direction);
        payload->parent = parent;
        payload->radius = radius;
        payload->size = 0.15f;
        obj->flags |= MOBY_SEE_THROUGH | MOBY_BLENDS_ADD;
        obj->rot[2] = FastAddRotations(fast_arc_tan(((float *)direction)[0], ((float *)direction)[1]), DEG(90));
        obj->rot[0] = -fast_arc_tan(vec_length_xy(direction), ((float *)direction)[2]);
        rotationRandom = math_random_angle();
        math_apply_axis_rotation_to_quat(obj->rot_rows[2], obj->rot_rows[2], obj->rot_rows[1], rotationRandom);
        math_apply_axis_rotation_to_quat(obj->rot_rows, obj->rot_rows, obj->rot_rows[1], rotationRandom);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 0x80;
        obj->scale = g_flying_shot_child_scale;
        obj->flags |= MOBY_OWN_MATRIX;
        payload->frames = 0;
        particleRandom = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(obj->position, 0xF, particleRandom * 0.3f, particleRandom, g_flying_shot_spark_effect_a, 0, 10, g_zero_vec_l23, 0.0f, 0);
        part_spawn_ground_effect(obj->position, 0xF, particleRandom * 0.04f, particleRandom * 0.4f, g_flying_shot_spark_effect_b, 1, -10, g_zero_vec_l23, 0.0f, 0);
        vel0 = g_flying_shot_vel_init_a;
        vel1 = g_flying_shot_vel_init_b;
        vel2 = g_flying_shot_vel_init_c;
        vel3 = g_flying_shot_vel_init_d;
        payload->vel_30 = vel0;
        payload->vel_34 = vel1;
        payload->vel_38 = vel2;
        payload->vel_3C = vel3;
    }
    return obj;
}
