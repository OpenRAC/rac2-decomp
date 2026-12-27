#include "common.h"

extern s32 g_cam_follow_index __attribute__((sda));

extern s32 g_cam_prev_follow_index __attribute__((sda));

extern s32 g_cam_boost_timer __attribute__((sda));

/* Arm one queue entry: seed its timers, scale them when it repeats, and start it. */
void cam_reset_follow_state(char *camera)
{
    char *cameraCopy = camera;

    cam_init_follow_offset(cameraCopy, 0);
    *(u16 *)(cameraCopy + 0x7E) = 0;
    g_cam_follow_index = -1;
    g_cam_prev_follow_index = -1;
    g_cam_boost_timer = -1;
}
