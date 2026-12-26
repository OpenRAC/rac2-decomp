#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
typedef int TI128 __attribute__((mode(TI)));
extern void euler_rotation_basis(void *, void *);
extern float math_random_float_range(float, float);
extern u8 *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);
extern float g_snivelak_spark_value __attribute__((sda));
extern s32 g_snivelak_spark_part_id_a __attribute__((sda));
extern s32 g_snivelak_spark_part_id_b __attribute__((sda));
extern u8 g_particle_template[] __attribute__((sda));

/* Spawns the 0xF7A object at the position with the velocity, hands it to its owner, and
   starts two particle bursts on it. */
u8 *snivelak_spawn_spark_projectile_pal(u8 *owner, TI128 *velocity, TI128 *position, float speed)
{
    Moby *obj;
    u8 *state;
    u8 *pos;
    float scale;
    obj = CreateMoby(0xF7A);
    if (obj) {
        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = *(s64 *)(owner + 0x38);
        pos = obj->position;
        qcopy(pos, position);
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        state = obj->pvars;
        qcopy(state, velocity);
        *(float *)(state + 0x14) = speed;
        *(float *)(state + 0x20) = 0.15f;
        *(u8 **)(state + 0x10) = owner;
        obj->flags |= 0x208;
        qcopy(obj->rot, owner + 0xF0);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 128;
        obj->scale = g_snivelak_spark_value;
        obj->flags |= MOBY_OWN_MATRIX;
        *(s32 *)(state + 0x24) = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(pos, 12, g_snivelak_spark_part_id_a, 0, 10, g_particle_template, scale * 0.3f, scale, 0.0f, 0);
        part_spawn_ground_effect(pos, 12, g_snivelak_spark_part_id_b, 1, -10, g_particle_template, scale * 0.04f, scale * 0.4f, 0.0f, 0);
    }
    return obj;
}
