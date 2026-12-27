#include "common.h"
#include "pal_units.h"

#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
extern void moby_spin_group_entities(s8 *, f32);
extern f32 g_snivelak_swing_angle __attribute__((sda));
extern f32 g_snivelak_swing_target_degrees __attribute__((sda));
extern f32 g_snivelak_swing_accel_arcsec __attribute__((sda));
extern f32 g_snivelak_swing_bounce_factor __attribute__((sda));
extern f32 g_snivelak_swing_speed;
extern f32 g_001B3AAC __attribute__((sda));

/* Swings an object to a set angle with a bounce, then stops once it has settled. */
void swing_to_angle_update_pal(Moby *moby) {
    f32 angle;
    f32 final_speed;
    f32 target_angle;
    f32 new_speed;
    u8 state;

    state = moby->state;
    switch (state) {
    case 0:
        if (flag_is_third_pending_set(moby) != 0) {
            g_snivelak_swing_angle = 0.0f;
            g_snivelak_swing_speed = 0.0f;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        new_speed = g_snivelak_swing_speed + (g_snivelak_swing_accel_arcsec * PAL_ACCEL(DEG_PER_SEC_SQ(1)));
        target_angle = g_snivelak_swing_target_degrees * DEG(1);
        angle = g_snivelak_swing_angle + new_speed;
        g_snivelak_swing_speed = new_speed;
        g_snivelak_swing_angle = angle;
        if (target_angle <= angle) {
            g_snivelak_swing_angle = target_angle;
            final_speed = new_speed * g_snivelak_swing_bounce_factor;
            g_001B3AAC = final_speed;
            if (math_fabs(final_speed) < PAL_SPEED(DEG_PER_SEC(1))) {
                moby_set_state(moby, 2, -1);
            }
        }
        moby_spin_group_entities(moby, g_snivelak_swing_angle);
        break;
    }
}
