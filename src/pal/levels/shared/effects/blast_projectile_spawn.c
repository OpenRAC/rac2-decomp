#include "names.h"
/* func_PAL_L12_0040CBA0, the PAL copy of func_L12_00408050: the same C with the two 15-frame
   effect durations become 12. */
#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
extern void euler_rotation_basis(void *, void *);
extern float math_random_float_range(float, float);
extern u8 *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, float, float, float, s32);
extern float g_blast_projectile_scale __attribute__((sda));
extern s32 g_blast_ground_effect_type_a __attribute__((sda));
extern s32 g_blast_ground_effect_type_b __attribute__((sda));
extern u8 g_zero_l12_vec[] MACRO_ADDR;

/* The func_L16_00413D10 spawner for the 0xEA5 object: places it at the position with the
   velocity, hands it to its owner, and starts two particle bursts on it. The burst table is a
   MACRO_ADDR object, so its lui/addiu pair is emitted again for each call. */
u8 *blast_projectile_spawn_pal(u8 *owner, TI128 *velocity, TI128 *position, float speed)
{
    Moby *obj;
    u8 *state;
    u8 *pos;
    float scale;
    obj = CreateMoby(0xEA5);
    if (obj) {
        obj->update_dist = 255;
        obj->draw_dist = 255;
        obj->in_view = 1;
        obj->state = 0;
        obj->light = *(s64 *)(owner + 0x38);
        pos = obj->position;
        qcopy(pos, position);
        state = obj->pvars;
        qcopy(state, velocity);
        *(float *)(state + 0x14) = speed;
        *(float *)(state + 0x20) = 0.15f;
        *(u8 **)(state + 0x10) = owner;
        obj->flags |= 0x208;
        qcopy(obj->rot, owner + 0xF0);
        euler_rotation_basis(obj->rot_rows, obj->rot);
        obj->alpha = 128;
        obj->scale = g_blast_projectile_scale;
        obj->flags |= MOBY_OWN_MATRIX;
        *(s32 *)(state + 0x24) = 0;
        scale = math_random_float_range(8.0f, 10.0f);
        part_spawn_ground_effect(pos, 12, g_blast_ground_effect_type_a, 0, 10, g_zero_l12_vec, scale * 0.3f, scale, 0.0f, 0);
        part_spawn_ground_effect(pos, 12, g_blast_ground_effect_type_b, 1, -10, g_zero_l12_vec, scale * 0.04f, scale * 0.4f, 0.0f, 0);
    }
    return obj;
}
