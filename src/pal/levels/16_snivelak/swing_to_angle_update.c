#include "common.h"
#include "pal_units.h"

#include "structs/moby.h"
extern s32 ref_L16_0041EBE8_00(s8 *);
extern void ref_L16_0041EBE8_01(s8 *, s32, s32);
extern f32 ref_L16_0041EBE8_02(f32);
extern void ref_L16_0041EBE8_03(s8 *, f32);
extern f32 g_snivelak_swing_angle __attribute__((sda));
extern f32 g_snivelak_swing_target_degrees __attribute__((sda));
extern f32 g_snivelak_swing_accel_arcsec __attribute__((sda));
extern f32 g_snivelak_swing_bounce_factor __attribute__((sda));
extern f32 g_snivelak_swing_speed;
extern f32 g_001B3AAC __attribute__((sda));

/* Swings an object to a set angle with a bounce, then stops once it has settled. */
void swing_to_angle_update_pal(Moby *moby) {
    f32 angle;
    f32 damped_velocity;
    f32 target_angle;
    f32 velocity;
    u8 state;

    state = moby->state;
    switch (state) {
    case 0:
        if (ref_L16_0041EBE8_00(moby) != 0) {
            g_snivelak_swing_angle = 0.0f;
            g_snivelak_swing_speed = 0.0f;
            ref_L16_0041EBE8_01(moby, 1, -1);
        }
        break;
    case 1:
        velocity = g_snivelak_swing_speed + (g_snivelak_swing_accel_arcsec * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        target_angle = g_snivelak_swing_target_degrees * DEG(1);
        angle = g_snivelak_swing_angle + velocity;
        g_snivelak_swing_speed = velocity;
        g_snivelak_swing_angle = angle;
        if (target_angle <= angle) {
            g_snivelak_swing_angle = target_angle;
            damped_velocity = velocity * g_snivelak_swing_bounce_factor;
            g_001B3AAC = damped_velocity;
            if (ref_L16_0041EBE8_02(damped_velocity) < PAL_SPEED(DEG_PER_SEC(1))) {
                ref_L16_0041EBE8_01(moby, 2, -1);
            }
        }
        ref_L16_0041EBE8_03(moby, g_snivelak_swing_angle);
        break;
    }
}
