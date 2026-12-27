#include "common.h"

extern s32 g_fade_level;
extern s32 g_fade_timer;
extern s32 g_001B26B4 __attribute__((sda));
extern f32 g_001B26B0 __attribute__((sda));

f32 fade_reduce_value_pal(f32 amount) {
    f32 remaining;
    f32 overshoot = 0.0f;

    if (g_fade_timer != 0) {
        return 0.0f;
    }
    remaining = g_001B26B0 - amount;
    g_001B26B0 = remaining;
    if (remaining < 0.0f) {
        overshoot = -remaining;
        *(s32*)(&g_fade_level) = 0;
    }
    g_001B26B4 = 0xC;
    return overshoot;
}
