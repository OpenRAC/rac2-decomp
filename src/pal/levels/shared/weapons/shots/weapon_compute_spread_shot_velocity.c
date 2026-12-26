#include "include_asm.h"

#include "common.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
typedef struct {
    u8 pad00[0x50];
    float scale;
    u8 pad54[0xE0 - 0x54];
} TableEntry;
extern u8 g_hoverbomb_weapon_index[];
extern WeaponRow g_weapon_l00_table[];
extern u8 g_scratch_vec_secondary[];
extern int g_spread_shot_count __attribute__((sda));
extern float g_spread_shot_angle __attribute__((sda));
extern void vec_scale_to_length(void *, void *, float);
extern void math_compute_aim_direction(void *, void *, float, float, float);
extern void vec_compute_object_to_target(void *, void *, void *, float);
extern float IntToFloat(int);
extern float FastAddRotations(float, float);
extern void math_build_axis_angle_quat(float, void *, void *);
extern void vec_rotate_by_quaternion(void *, void *, void *);

/* Build a per-frame step vector in out from the hero or object, rotated by a mode-dependent spread. */
void weapon_compute_spread_shot_velocity_pal(u8 *obj, u8 *out, int mode, u8 *flag)
{
    float factor;
    float angle;
    float denom;
    float spread;
    float axis[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    Hero *hero = &g_hero;

    {
        int index = g_hoverbomb_weapon_index[0];
        TableEntry *entry = (TableEntry *)&g_weapon_l00_table[index].is_weapon;

        factor = entry->scale * 0.020000001f;
    }

    if (hero->item_near_wall == 1) {
        vec_scale_to_length(out, obj + 0xD0, -factor);
        qcopy(axis, obj + 0xC0);
    } else {
        vec_scale_to_length(out, (hero->facing), factor);
        qcopy(axis, (hero->basis[2]));
        if (hero->item_mode != 0) {
            math_compute_aim_direction(out, flag, factor, 32.0f, 0.6981318f);
            qcopy(axis, g_scratch_vec_secondary);
        }
    }

    if (g_hero.aim_target != 0)
        vec_compute_object_to_target(g_hero.aim_target, flag, out, factor);

    factor = IntToFloat(mode);
    denom = IntToFloat(g_spread_shot_count - 1);
    factor = factor / denom;
    spread = ((g_spread_shot_angle * 0.017453294f) * 2.0f) * factor;
    if (mode != 2) {
        float *rot = rotation;

        angle = FastAddRotations(-(g_spread_shot_angle * 0.017453294f), spread);
        math_build_axis_angle_quat(angle, rot, axis);
        vec_rotate_by_quaternion(out, out, rot);
    }
}
