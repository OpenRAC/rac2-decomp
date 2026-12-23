#include "common.h"

typedef struct {
    char pad[0x60];
    unsigned short count;
    unsigned short pad62;
    unsigned int best;
    unsigned int flags;
} Counter;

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

extern float g_stick_axis_x[];
extern float g_stick_axis_y[];
extern s32 g_ship_steer_option MACRO_ADDR;
extern s32 g_invert_aim_option MACRO_ADDR;
extern s32 g_current_map_index MACRO_ADDR;
extern unsigned int g_frame_counter MACRO_ADDR;
extern Counter g_progress_statistics;
extern s32 g_ship_steer_hold_frames __attribute__((sda));
extern s32 g_ship_steer_hold_counted __attribute__((sda));
extern float ref_L00_00424F98_02 __attribute__((sda));
extern float g_ship_throttle_divisor SDATA(ref_L00_00424F98_03);

/* The vehicle's steering and throttle inputs, with the stunt counter: holding the
   stick centred for a second counts one run and records the best time. */
void ship_read_steer_and_throttle(char *vehicle, float *steerOut, float *throttle_out)
{
    Input *input = (Input *)(*(char **)(vehicle + 0x70) + 0x1C0);
    Counter *counter;
    unsigned int run_count;
    float stick_y;

    if (input->flags & 1) {
        *steerOut = 0.0f;
    } else {
        *steerOut = g_stick_axis_x[0];
        if (g_ship_steer_option == 0)
            *steerOut = -*steerOut;
    }
    if (*steerOut == 0.0f) {
        g_ship_steer_hold_frames = 0;
        g_ship_steer_hold_counted = 0;
        if (input->steer != 0.0f)
            *steerOut = input->steer;
    } else {
        input->steer_out = ref_L00_00424F98_02;
        counter = &g_progress_statistics;
        run_count = counter->count;
        if ((unsigned short)run_count < 3U) {
            g_ship_steer_hold_frames++;
            if (g_ship_steer_hold_counted == 0 && g_ship_steer_hold_frames > 0x3C) {
                if ((unsigned short)run_count < 0xFFFF)
                    counter->count = run_count + 1;
                if (g_frame_counter > counter->best)
                    counter->best = g_frame_counter;
                g_ship_steer_hold_counted = 1;
                counter->flags = (counter->flags | (1u << g_current_map_index)) | 0x80000000u;
            }
        }
    }
    if (input->flags & 2) {
        *throttle_out = 0.0f;
    } else {
        stick_y = g_stick_axis_y[0];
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
