#include "names.h"
/* Spawns a child like func_L23_004280D8: copies the launch direction and position, aims it, and
   queues its two particle trails (func_002C2210). The table address is an .sdata macro
   word, rebuilt for each call. */

#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern float g_fast_shot_child_param __attribute__((sda));
extern s32 g_fast_shot_trail_id __attribute__((sda));
extern s32 g_fast_shot_spark_effect __attribute__((sda));
extern u8 g_zero_l23_vec[] MACRO_ADDR;

extern float fast_arc_tan(float, float);
extern float FastAddRotations(float, float);
extern float vec_length_xy(void *);
extern float math_random_angle(void);
extern float math_random_float_range(float, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void euler_rotation_basis(void *, void *);
extern void *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);

/* Creates a second kind of child shot with a particle trail, launched from a parent object
   in a given direction. */
u8 *fast_shot_create_child(u8 *parent, TI128 *direction, TI128 *position, s32 hit_state, float radius) {
    Moby *obj = CreateMoby(0x1237 /* moby class 4663 */);
    u8 *payload;
    float rotationRandom;
    float particleRandom;
    s32 trail;

    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->in_view = 1;
        obj->unk_BC = hit_state;
        obj->state = 0;
        obj->light = *(s64 *)(parent + 0x38);
        qcopy(obj->position, position);
        payload = obj->pvars;
        qcopy(payload, direction);
        *(u8 **)(payload + 0x10) = parent;
        *(float *)(payload + 0x14) = radius;
        *(float *)(payload + 0x20) = 0.15f;
        obj->flags |= 0x208;
        obj->rot[2] = FastAddRotations(fast_arc_tan(((float *)direction)[0], ((float *)direction)[1]), 1.5707965f);
        obj->rot[0] = -fast_arc_tan(vec_length_xy(direction), ((float *)direction)[2]);
        rotationRandom = math_random_angle();
        math_apply_axis_rotation_to_quat(obj->rot_rows[2], obj->rot_rows[2], obj->rot_rows[1], rotationRandom);
        math_apply_axis_rotation_to_quat(obj->rot_rows, obj->rot_rows, obj->rot_rows[1], rotationRandom);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 0x80;
        obj->scale = g_fast_shot_child_param;
        obj->flags |= MOBY_OWN_MATRIX;
        *(s32 *)(payload + 0x24) = 0;
        particleRandom = math_random_float_range(8.0f, 10.0f);
        trail = g_fast_shot_trail_id;
        *(s32 *)(payload + 0x2C) = 0;
        part_spawn_ground_effect(obj->position, 0xF, trail, 0, 10, g_zero_l23_vec, particleRandom * 0.3f, particleRandom, 0.0f, 0);
        part_spawn_ground_effect(obj->position, 0xF, g_fast_shot_spark_effect, 1, -10, g_zero_l23_vec, particleRandom * 0.04f, particleRandom * 0.4f, 0.0f, 0);
    }
    return obj;
}
