#include "common.h"
#include "game/moby.h"
#include "vector_math.h"

/* Flickers the glow light colour of a moby and fades its brightness byte up (when on) or down (when off) (PAL). */
void glow_flicker_update_pal(void *moby, float *phase, int enable) {
    unsigned char *bytes = (unsigned char *)moby;
    float wave;
    int color;

    if (bytes[0x23] == 0 && enable == 0)
        return;

    wave = FastAddRotations(*phase, 0.17453296f);
    *phase = wave;
    wave = FastSin(wave);
    color = FastTweenColor(0x8000C020, 0x80008000, (wave + 0.5f) * 0.5f);
    if (math_random_float_range(0.0f, 1.0f) < 0.05f)
        color = FastTweenColor(color, 0x8080FFFF, 0.3f);
    moby_set_light_color(moby, color);

    if (enable != 0) {
        if (bytes[0x23] < 0x3D)
            bytes[0x23] = bytes[0x23] + 3;
        else
            bytes[0x23] = 0x40;
    } else {
        if (bytes[0x23] >= 4)
            bytes[0x23] = bytes[0x23] - 3;
        else
            bytes[0x23] = 0;
    }
}

