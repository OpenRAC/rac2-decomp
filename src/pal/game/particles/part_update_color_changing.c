#include "common.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/particles.h"


/* Like part_update_drift with a second vector at +0x30 scaled into the motion. Its
 * address e is an integer: retail loads that vector's last two words only after
 * the first vector is stored, the order alias analysis gives an untraced base. */
void part_update_color_changing_pal(char *particle)
{
    char *d = particle + 32;
    int drift_address = (int)particle + 48;
    float drift_step[4], direction[4], drift[4], step[4];
    int color, alpha, fading, spin;
    float size0, size1, speed, speed_end, drift_scale, left, done, full_alpha, lost_alpha;
    direction[3] = 0;
    direction[0] = *(float *)d; direction[1] = *(float *)(d + 4); direction[2] = *(float *)(d + 8);
    drift[0] = *(float *)drift_address; drift[1] = *(float *)(drift_address + 4); drift[2] = *(float *)(drift_address + 8); drift[3] = 0;
    color = *(unsigned char *)(d + 0xC) & 15;
    alpha = (*(unsigned char *)(d + 0xC) >> 4) | 0x70;
    color |= (color << 16) | (color << 8);
    spin = *(unsigned char *)(d + 0xD) >> 4;
    fading = *(unsigned char *)(d + 0xD) & 15;
    size0 = IntToFloat(*(unsigned char *)(d + 0x1E)) * 1640.625f;
    size1 = IntToFloat(*(unsigned char *)(d + 0x1F)) * 1640.625f;
    speed = IntToFloat(*(unsigned char *)(d + 0x1C)) * (1.0f / 128);
    speed_end = IntToFloat(*(unsigned char *)(d + 0x1D)) * (1.0f / 128);
    drift_scale = IntToFloat(*(unsigned char *)(d + 0xF)) * (1.0f / 128);
    vec_transform_or_copy(particle + 16, particle + 16);
    left = IntToFloat(*(short *)(particle + 0xA));
    left /= IntToFloat(*(unsigned char *)(d + 0xE)); done = 1.0f - left;
    if (!fading) {
        *(int *)(particle + 4) = FastTweenColor(0x103080, color, done) | (alpha << 24);
        *(float *)(particle + 0xC) = size0 + (size1 - size0) * done;
        speed += (speed_end - speed) * done;
        FastVecScale(drift_step, drift, drift_scale * math_square(done));
    } else {
        speed = speed_end;
        full_alpha = IntToFloat(alpha); lost_alpha = IntToFloat(alpha);
        lost_alpha *= math_square(done);
        *(int *)(particle + 4) = color | (FloatToInt(full_alpha - lost_alpha) << 24);
        FastVecScale(drift_step, drift, drift_scale);
    }
    vec_scale_to_length(step, direction, speed);
    FastVecAdd(particle + 16, particle + 16, step);
    FastVecAdd(particle + 16, drift_step, particle + 16);
    *(unsigned char *)(particle + 8) += spin;
    if (FastDecTimer(particle + 10)) {
        if (!fading) {
            *(unsigned char *)(d + 0xE) = 17;
            *(unsigned char *)(d + 0xD) |= 1;
            *(short *)(particle + 0xA) = 17;
        } else part_kill(particle);
    }
}
