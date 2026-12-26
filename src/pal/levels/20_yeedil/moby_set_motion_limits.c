#include "common.h"
#include "pal_units.h"
#include "pvars/yeedil_boss.h"
#include "structs/moby.h"
#include "game/moby.h"

extern float g_motion_limit_speed __attribute__((sda));
extern float g_motion_limit_accel __attribute__((sda));
extern float g_motion_limit_small_angle __attribute__((sda));
extern float g_motion_limit_angle __attribute__((sda));

/* Sets the motion limits of a moby from four stored settings, converting them to game units. (PAL: 50 Hz scale) */
void moby_set_motion_limits_pal(char *moby) {
    moby_set_controller_speed_limits(moby, g_motion_limit_accel * PAL_ACCEL(PER_SEC_SQ(1)),
                  g_motion_limit_speed * PAL_SPEED(PER_SEC(1)),
                  g_motion_limit_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                  g_motion_limit_angle * PAL_SPEED(DEG_PER_SEC(1)));
}

extern float g_motion_range_speed __attribute__((sda));
extern float g_motion_range_accel __attribute__((sda));
extern float g_motion_range_angle __attribute__((sda));
extern float g_motion_range_small_angle __attribute__((sda));

/* Sets the motion limits of a moby like the function above, and also stores an extra range value. (PAL) */
void moby_set_motion_limits_range_pal(Moby *moby, float chase_range) {
    YeedilBossVars *state = moby->pvars;

    moby_set_controller_speed_limits(moby, g_motion_range_accel * PAL_ACCEL(PER_SEC_SQ(1)),
                  g_motion_range_speed * PAL_SPEED(PER_SEC(1)),
                  g_motion_range_small_angle * PAL_ACCEL(DEG_PER_SEC_SQ(1)),
                  g_motion_range_angle * PAL_SPEED(DEG_PER_SEC(1)));
    state->move.arrive_distance = chase_range;
}
