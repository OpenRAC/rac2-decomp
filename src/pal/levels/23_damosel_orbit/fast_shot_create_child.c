#include "common.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/fast_shot.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float g_fast_shot_child_param __attribute__((sda));
extern s32 g_fast_shot_trail_id __attribute__((sda));
extern s32 g_fast_shot_spark_effect __attribute__((sda));
extern u8 g_zero_vec_l23[] MACRO_ADDR;
extern void *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);

/* Creates a child shot of the parent moving along its direction, with a ground effect trail. (PAL) */
u8 *fast_shot_create_child_pal(Moby *parent, VecQuad *direction, VecQuad *start_pos, s32 hit_state, float shot_damage) {
    Moby *obj = CreateMoby(MOBY_CLASS_FAST_SHOT);
    FastShotVars *payload;
    float rotationRandom;
    float particle_random;
    s32 trail;

    if (obj != 0) {
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->in_view = 1;
        obj->command = hit_state;
        obj->state = 0;
        obj->light = (s64)parent->light;
        qcopy(obj->position, start_pos);
        payload = obj->pvars;
        qcopy(payload, direction);
        payload->parent = parent;
        payload->radius = shot_damage;
        payload->size = 0.15f;
        obj->flags |= MOBY_SEE_THROUGH | MOBY_BLENDS_ADD;
        obj->rot[2] = FastAddRotations(fast_arc_tan(((float *)direction)[0], ((float *)direction)[1]), DEG(90));
        obj->rot[0] = -fast_arc_tan(vec_length_xy(direction), ((float *)direction)[2]);
        rotationRandom = math_random_angle();
        math_apply_axis_rotation_to_quat(obj->rot_rows[2], obj->rot_rows[2], obj->rot_rows[1], rotationRandom);
        math_apply_axis_rotation_to_quat(obj->rot_rows, obj->rot_rows, obj->rot_rows[1], rotationRandom);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 0x80;
        obj->scale = g_fast_shot_child_param;
        obj->flags |= MOBY_OWN_MATRIX;
        payload->frames = 0;
        particle_random = math_random_float_range(8.0f, 10.0f);
        trail = g_fast_shot_trail_id;
        payload->counter = 0;
        part_spawn_ground_effect(obj->position, 0xC, trail, 0, 10, g_zero_vec_l23, particle_random * 0.3f, particle_random, 0.0f, 0);
        part_spawn_ground_effect(obj->position, 0xC, g_fast_shot_spark_effect, 1, -10, g_zero_vec_l23, particle_random * 0.04f, particle_random * 0.4f, 0.0f, 0);
    }
    return obj;
}
