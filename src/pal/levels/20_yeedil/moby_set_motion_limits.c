#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobySetVars {
    /* 0x00 */ u8 pad_00[0x84];
    /* 0x84 */ f32 range;
} YeedilMobySetVars;

extern float g_motion_limit_speed __attribute__((sda));
extern float g_motion_limit_accel __attribute__((sda));
extern float g_motion_limit_small_angle __attribute__((sda));
extern float g_motion_limit_angle __attribute__((sda));
extern void moby_set_controller_speed_limits(char *, float, float, float, float);

/* Sets the motion limits of a moby from four stored settings, converting them to game units. (PAL: 50 Hz scale) */
void moby_set_motion_limits_pal(char *moby) {
    moby_set_controller_speed_limits(moby, g_motion_limit_accel * 0.00040000002f,
                  g_motion_limit_speed * 0.020000001f,
                  g_motion_limit_small_angle * 6.981318e-06f,
                  g_motion_limit_angle * 0.0003490659f);
}

extern float g_motion_range_speed __attribute__((sda));
extern float g_motion_range_accel __attribute__((sda));
extern float g_motion_range_angle __attribute__((sda));
extern float g_motion_range_small_angle __attribute__((sda));

/* Sets the motion limits of a moby like the function above, and also stores an extra range value. (PAL) */
void moby_set_motion_limits_range_pal(Moby *moby, float chase_range) {
    YeedilMobySetVars *state = moby->pvars;

    moby_set_controller_speed_limits(moby, g_motion_range_accel * 0.00040000002f,
                  g_motion_range_speed * 0.020000001f,
                  g_motion_range_small_angle * 6.981318e-06f,
                  g_motion_range_angle * 0.0003490659f);
    state->range = chase_range;
}
