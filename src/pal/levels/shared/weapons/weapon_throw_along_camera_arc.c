#include "common.h"
#include "pal_units.h"

#include "structs/hero.h"
extern f32 g_weapon_arc_throw_speed __attribute__((sda));
extern f32 g_weapon_arc_throw_max_distance __attribute__((sda));
extern f32 g_weapon_arc_throw_min_distance __attribute__((sda));
extern f32 g_weapon_arc_throw_gravity __attribute__((sda));
extern s32 ref_L00_003DC1C0_04(s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 ref_L00_003DC1C0_05(f32, f32);
extern void ref_L00_003DC1C0_06(s32, s32, s32, f32);
extern void ref_L00_003DC1C0_07(s32, s32, s32, s32, f32, f32, f32, f32);

/* Tries to throw something in an arc away from the camera and, if that fails, tilts the vector a little (PAL: 50 Hz scales). */
s32 weapon_throw_along_camera_arc_pal(s32 object, s32 out_vector, s32 unused, s32 flags) {
    s32 target;
    s32 result;

    result = ref_L00_003DC1C0_04((s32)g_hero.moby + 0xC0, 5, 0, flags, g_weapon_arc_throw_max_distance, g_hero.motion.rot[2], 0.3926991f, 0.3926991f);
    ref_L00_003DC1C0_07(out_vector, object + 0x10, result, 0, g_weapon_arc_throw_min_distance, ref_L00_003DC1C0_05(g_weapon_arc_throw_min_distance, g_weapon_arc_throw_max_distance), g_weapon_arc_throw_speed * PAL_SPEED(PER_SEC(1)), g_weapon_arc_throw_gravity * PAL_ACCEL(PER_SEC_SQ(1)));
    if (result == 0) {
        target = (s32)g_hero.moby + 0xE0;
        ref_L00_003DC1C0_06(out_vector, out_vector, target, ref_L00_003DC1C0_05(-0.19634955f, 0.19634955f));
    }
    return result;
}
