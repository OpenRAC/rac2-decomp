#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* math_ping_pong_blend_values_pal, the PAL copy of math_ping_pong_blend_values: the same C, with span scaled to 50 Hz at each use. */
extern int g_ping_pong_counter_a __attribute__((sda));
extern int g_ping_pong_counter_b __attribute__((sda));

/* Blends two colors back and forth over a time span using a shared counter (PAL: span scaled to 50 Hz). */
int math_ping_pong_blend_values_pal(int first, int second, int span, int mode, int reset)
{
    int *counter = &g_ping_pong_counter_b;
    int phase;
    float amount;
    if (mode == 0) counter = &g_ping_pong_counter_a;
    ++*counter;
    if (reset)
        *counter = 0;
    phase = *counter % PAL_FRAMES(span * 2);
    if (phase >= PAL_FRAMES(span))
        amount = 1.0f - (float)(phase - PAL_FRAMES(span)) / (float)(PAL_FRAMES(span));
    else
        amount = (float)phase / (float)(PAL_FRAMES(span));
    return FastTweenColor(second, first, amount);
}
