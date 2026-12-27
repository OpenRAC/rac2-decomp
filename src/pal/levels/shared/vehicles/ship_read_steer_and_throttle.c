/* ship_read_steer_and_throttle_pal, the PAL copy of ship_read_steer_and_throttle: the same C, where the
   count limit 0x3C becomes 0x32 and the best time is scaled for 50 Hz, in the test
   and in the store. */
#include "common.h"
#include "pal_frames.h"
#include "structs/pad.h"
#include "structs/usage_stat.h"

/* The vehicle's input block, at +0x1C0 of its motion record. */
typedef struct {
    char pad0[0x10];
    int flags;
    float steer_out;
    char pad18[4];
    float steer;
    char pad20[4];
    float throttle;
} Input;

extern s32 g_ship_steer_option MACRO_ADDR;
extern s32 g_invert_aim_option MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern unsigned int g_frame_counter MACRO_ADDR;
extern UsageStat g_progress_statistics[];
extern s32 g_ship_steer_hold_frames __attribute__((sda));
extern s32 g_ship_steer_hold_counted __attribute__((sda));
extern float g_cam_rotation_param __attribute__((sda));
extern float g_ship_throttle_divisor SDATA(D_L00_001B14C4);

/* The vehicle's steering and throttle inputs, with the stunt counter: holding the
   stick centred for a second counts one run and records the best time. */
void ship_read_steer_and_throttle_pal(char *vehicle, float *steerOut, float *throttle_out)
{
    Input *input = (Input *)(*(char **)(vehicle + 0x70) + 0x1C0);
    unsigned int run_count;
    float stick_y;

    if (input->flags & 1) {
        *steerOut = 0.0f;
    } else {
        *steerOut = g_pad_state.analog[RIGHT_X];
        if (g_ship_steer_option == 0)
            *steerOut = -*steerOut;
    }
    if (*steerOut == 0.0f) {
        g_ship_steer_hold_frames = 0;
        g_ship_steer_hold_counted = 0;
        if (input->steer != 0.0f)
            *steerOut = input->steer;
    } else {
        input->steer_out = g_cam_rotation_param;
        run_count = g_progress_statistics[8].count;
        if ((unsigned short)run_count < 3) {
            g_ship_steer_hold_frames++;
            if (g_ship_steer_hold_counted == 0 && g_ship_steer_hold_frames > 0x32) {
                if ((unsigned short)run_count < 0xFFFF)
                    g_progress_statistics[8].count = run_count + 1;
                if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[8].last_time)
                    g_progress_statistics[8].last_time = PAL_FRAMES(g_frame_counter);
                g_ship_steer_hold_counted = 1;
                g_progress_statistics[8].level_mask = (g_progress_statistics[8].level_mask | (1 << g_current_map_index)) | 0x80000000;
            }
        }
    }
    if (input->flags & 2) {
        *throttle_out = 0.0f;
    } else {
        stick_y = g_pad_state.analog[RIGHT_Y];
        *throttle_out = -stick_y;
        if (g_invert_aim_option == 0)
            *throttle_out = stick_y;
        if (*throttle_out != 0.0f)
            return;
    }
    {
        float throttle = input->throttle;
        *throttle_out = throttle / g_ship_throttle_divisor;
    }
}
