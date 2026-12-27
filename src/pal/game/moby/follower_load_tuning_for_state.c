#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "structs/flight_motion.h"
/* follower_load_tuning_for_state_pal, the PAL copy of follower_load_tuning_for_state: the same C, with the 60 Hz values scaled by 6/5
 * for 50 Hz and both rates multiplied by 1.2f at the end. */

extern float g_follower_height_scale __attribute__((sda));
extern float g_follower_pull_speed __attribute__((sda));
extern float g_follower_max_scale __attribute__((sda));

/* Loads the follow speed, pull and range settings that match the follower's current state (PAL: scaled for 50 Hz). */
void follower_load_tuning_for_state_pal(unsigned char *owner)
{
    FlightMotion *object = moby_get_flight_motion(owner);
    int state;

    if (!object)
        return;
    if (*(unsigned char **)(&object->leader))
        state = follower_get_state(*(unsigned char **)(&object->leader));
    else
        state = follower_get_state(owner);
    if (state == 3) {
        g_follower_height_scale = PAL_SPEED(PER_SEC(25));
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 1) {
        g_follower_height_scale = 0.48000002f;
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 13) {
        g_follower_height_scale = 0.48000002f;
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 2) {
        g_follower_height_scale = PAL_SPEED(PER_SEC(8));
        g_follower_pull_speed = 0.005f;
        g_follower_max_scale = 0.025f;
    } else if (state == 5) {
        g_follower_height_scale = PAL_SPEED(PER_SEC(25));
        g_follower_pull_speed = 0.04f;
        g_follower_max_scale = 0.2f;
    } else if (state == 6) {
        g_follower_height_scale = PAL_SPEED(PER_SEC(22));
        g_follower_pull_speed = 0.03f;
        g_follower_max_scale = 0.15f;
    } else if (state == 4) {
        g_follower_height_scale = PAL_SPEED(0.5f);
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 8) {
        g_follower_height_scale = PAL_SPEED(PER_SEC(25));
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 7) {
        g_follower_height_scale = PAL_SPEED(PER_SEC(10));
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 11) {
        g_follower_height_scale = PAL_SPEED(0.5f);
        g_follower_pull_speed = 0.02f;
        g_follower_max_scale = 0.1f;
    } else if (state == 12) {
        float *duration = *(float **)(&object->path_speed);
        g_follower_height_scale = duration ? *duration * 0.020000001f : PAL_SPEED(PER_SEC(10));
        g_follower_pull_speed = 0.005f;
        g_follower_max_scale = 0.025f;
    }
    if (object->is_on_screen && state != 11 && state != 2 && state != 12) {
        g_follower_pull_speed *= 0.7f;
        g_follower_max_scale *= 0.7f;
    }
    g_follower_pull_speed *= 1.2f;
    g_follower_max_scale *= 1.2f;
}
