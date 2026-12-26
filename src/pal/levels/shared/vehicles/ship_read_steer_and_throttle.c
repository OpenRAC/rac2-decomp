/* ship_read_steer_and_throttle_pal, the PAL copy of ship_read_steer_and_throttle: the same C, where the
   count limit 0x3C becomes 0x32 and the best time is scaled for 50 Hz, in the test
   and in the store. */
#include "common.h"
#include "structs/usage_stat.h"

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
extern UsageStat g_progress_statistics[];
extern s32 g_ship_steer_hold_frames __attribute__((sda));
extern s32 g_ship_steer_hold_counted __attribute__((sda));
extern float ref_L00_00424F98_02 __attribute__((sda));
extern float g_ship_throttle_divisor SDATA(ref_L00_00424F98_03);

/* The vehicle's steering and throttle inputs, with the stunt counter: holding the
   stick centred for a second counts one run and records the best time. */
void ship_read_steer_and_throttle_pal(char *obj, float *x, float *y)
{
    Input *input = (Input *)(*(char **)(obj + 0x70) + 0x1C0);
    unsigned int count;
    float stick_y;

    if (input->flags & 1) {
        *x = 0.0f;
    } else {
        *x = g_stick_axis_x[0];
        if (g_ship_steer_option == 0)
            *x = -*x;
    }
    if (*x == 0.0f) {
        g_ship_steer_hold_frames = 0;
        g_ship_steer_hold_counted = 0;
        if (input->steer != 0.0f)
            *x = input->steer;
    } else {
        input->steer_out = ref_L00_00424F98_02;
        count = g_progress_statistics[8].count;
        if ((unsigned short)count < 3U) {
            g_ship_steer_hold_frames++;
            if (g_ship_steer_hold_counted == 0 && g_ship_steer_hold_frames > 0x32) {
                if ((unsigned short)count < 0xFFFF)
                    g_progress_statistics[8].count = count + 1;
                if (((s32)(g_frame_counter) * 5 + 2) / 6 > g_progress_statistics[8].last_time)
                    g_progress_statistics[8].last_time = ((s32)(g_frame_counter) * 5 + 2) / 6;
                g_ship_steer_hold_counted = 1;
                g_progress_statistics[8].level_mask = (g_progress_statistics[8].level_mask | (1u << g_current_map_index)) | 0x80000000u;
            }
        }
    }
    if (input->flags & 2) {
        *y = 0.0f;
    } else {
        stick_y = g_stick_axis_y[0];
        *y = -stick_y;
        if (g_invert_aim_option == 0)
            *y = stick_y;
        if (*y != 0.0f)
            return;
    }
    {
        float throttle = input->throttle;
        *y = throttle / g_ship_throttle_divisor;
    }
}
