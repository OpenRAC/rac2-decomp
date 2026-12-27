#include "common.h"
#include "game/math.h"


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 off_time;
    /* 0x14 */ f32 fade_in_time;
    /* 0x18 */ f32 on_time;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 pad_20[0xC4];
    /* 0xE4 */ f32 period;
} ComputePeriodicLightBlendParams;

/* Periodic light blend: hold at zero, ease in, hold at one, then ease out.
 * Debug line labels preserve the retail division padding. */
f32 ComputePeriodicLightBlend(ComputePeriodicLightBlendParams *params, f32 time)
{
    f32 phase_time = time;
    f32 period = params->period;
    f32 off_time = params->off_time;
    s32 cycles = (s32)(phase_time / period);

    phase_time = phase_time - (f32)cycles * period;
    if (phase_time < off_time)
        return 0.0f;
    phase_time = phase_time - off_time;
    {
        f32 fade_in_time = params->fade_in_time;
        if (phase_time < fade_in_time) {
            return math_smooth_step(phase_time / fade_in_time);
        }
        phase_time = phase_time - fade_in_time;
    }
    {
        f32 on_time = params->on_time;
        if (phase_time < on_time)
            return 1.0f;
        phase_time = phase_time - on_time;
        return 1.0f - math_smooth_step(phase_time / params->unk_1C);
    }
}
