#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"


#include "structs/weapon_row.h"
#include "structs/hero.h"
extern u8 g_hoverbomb_weapon_index[];
extern CameraSystem g_camera_l00;
extern int g_spread_shot_count __attribute__((sda));
extern float g_spread_shot_angle __attribute__((sda));
extern void math_compute_aim_direction(void *, void *, float, float, float);
extern void vec_compute_object_to_target(void *, void *, void *, float);
extern void math_build_axis_angle_quat(float, void *, void *);

/* Build a per-frame step vector in out from the hero or object, rotated by a mode-dependent spread. */
void weapon_compute_spread_shot_velocity_pal(Moby *obj, u8 *out, int mode, u8 *flag)
{
    float factor;
    float angle;
    float denom;
    float spread;
    float axis[4] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));

    {
        int index = g_hoverbomb_weapon_index[0];
        WeaponRow *entry = (WeaponRow *)&g_weapon_table_l00[index].is_weapon;

        factor = entry->shot_speed * PAL_SPEED(PER_SEC(1));
    }

    if (g_hero.item_near_wall == 1) {
        vec_scale_to_length(out, obj->rot_rows[1], -factor);
        qcopy(axis, obj->rot_rows[0]);
    } else {
        vec_scale_to_length(out, g_hero.facing, factor);
        qcopy(axis, g_hero.basis[2]);
        if (g_hero.item_mode != 0) {
            math_compute_aim_direction(out, flag, factor, 32.0f, DEG(40));
            qcopy(axis, g_camera_l00.matrix[2]);
        }
    }

    if (g_hero.aim_target != 0)
        vec_compute_object_to_target(g_hero.aim_target, flag, out, factor);

    factor = IntToFloat(mode);
    denom = IntToFloat(g_spread_shot_count - 1);
    factor = factor / denom;
    spread = ((g_spread_shot_angle * DEG(1)) * 2.0f) * factor;
    if (mode != 2) {
        float *rot = rotation;

        angle = FastAddRotations(-(g_spread_shot_angle * DEG(1)), spread);
        math_build_axis_angle_quat(angle, rot, axis);
        vec_rotate_by_quaternion(out, out, rot);
    }
}
