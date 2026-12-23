#include "include_asm.h"
#include "names.h"

typedef float f32;
typedef int s32;

extern f32 math_smooth_step(f32 value);

/* Periodic light blend: hold at zero, ease in, hold at one, then ease out.
 * Debug line labels preserve the retail division padding. */
f32 ComputePeriodicLightBlend(char *params, f32 time)
{
    f32 phase_time = time;
    f32 period = *(f32 *)(params + 0xE4);
    f32 off_time = *(f32 *)(params + 0x10);
    s32 cycles = (s32)(phase_time / period);

    phase_time = phase_time - (f32)cycles * period;
    if (phase_time < off_time)
        return 0.0f;
    phase_time = phase_time - off_time;
    {
        f32 fade_in_time = *(f32 *)(params + 0x14);
        if (phase_time < fade_in_time) {
            return math_smooth_step(phase_time / fade_in_time);
        }
        phase_time = phase_time - fade_in_time;
    }
    {
        f32 on_time = *(f32 *)(params + 0x18);
        if (phase_time < on_time)
            return 1.0f;
        phase_time = phase_time - on_time;
        return 1.0f - math_smooth_step(phase_time / *(f32 *)(params + 0x1C));
    }
}
